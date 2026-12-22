#include <stdio.h>
#include <string>
#include <stdint.h>
#include <inttypes.h>
#include <ctype.h>
#include <filesystem>

static int is_valid_name(const char *name)
{
    if (!name || !*name)
        return 0;

    if (!isalpha((unsigned char)*name) && *name != '_')
        return 0;

    for (name++; *name; name++)
    {
        if (!isalnum((unsigned char)*name) && *name != '_')
            return 0;
    }

    return 1;
}

int extract_hex(
    const char *input_path,
    const char *output_path,
    const char *name)
{
    const std::filesystem::path folder = "Output";
    const std::filesystem::path filename = std::filesystem::path(output_path).filename();
    if (filename.empty() || filename == "." || filename == "..")
    {
        fprintf(stderr, "Invalid output filename.\n");
        return 1;
    }

    const std::string destination = (folder / filename).string();
    FILE *input = fopen(input_path, "rb");

    if (!input)
    {
        perror("Could not open input file");
        return 1;
    }

    unsigned char buffer[65536];
    size_t bytes_read;
    uint64_t size = 0;

    while ((bytes_read = fread(buffer, 1, sizeof buffer, input)) > 0)
    {
        if (UINT64_MAX - size < bytes_read)
        {
            fprintf(stderr, "Input file exceeds the maximum supported size.\n");
            fclose(input);
            return 1;
        }

        size += bytes_read;
    }

    if (ferror(input) || size == 0)
    {
        fprintf(stderr, "Could not read the input file or the file is empty.\n");
        fclose(input);
        return 1;
    }

    if (fseek(input, 0, SEEK_SET) != 0)
    {
        perror("Could not rewind input file");
        fclose(input);
        return 1;
    }

    std::error_code directory_error;
    std::filesystem::create_directory(folder, directory_error);
    if (directory_error)
    {
        fprintf(stderr, "Could not create the Output directory: %s\n",
                directory_error.message().c_str());
        fclose(input);
        return 1;
    }

    FILE *output = fopen(destination.c_str(), "wx");

    if (!output)
    {
        perror("Could not create output file (choose a filename that does not already exist)");
        fclose(input);
        return 1;
    }

    setvbuf(output, NULL, _IOFBF, 1024 * 1024);

    fprintf(
        output,
        "inline unsigned char %s[%" PRIu64 "] = {\n",
        name,
        size
    );

    uint64_t bytes_written = 0;
    unsigned int column = 0;
    int error = 0;

    char line[16 * 6 + 8];
    size_t used = 0;
    const char hex[] = "0123456789ABCDEF";

    while ((bytes_read = fread(buffer, 1, sizeof buffer, input)) > 0)
    {
        for (size_t i = 0; i < bytes_read; i++)
        {
            if (column == 0)
            {
                used = 0;

                for (int j = 0; j < 4; j++)
                    line[used++] = ' ';
            }

            unsigned char byte = buffer[i];

            line[used++] = '0';
            line[used++] = 'x';
            line[used++] = hex[byte >> 4];
            line[used++] = hex[byte & 0x0F];
            line[used++] = ',';
            line[used++] = ' ';

            column++;
            bytes_written++;

            if (column == 16)
            {
                line[used++] = '\n';

                if (fwrite(line, 1, used, output) != used)
                {
                    error = 1;
                    goto cleanup;
                }

                column = 0;
            }
        }
    }

    if (column != 0)
    {
        line[used++] = '\n';

        if (fwrite(line, 1, used, output) != used)
            error = 1;
    }

    if (fprintf(output, "};\n") < 0)
        error = 1;

cleanup:
    if (ferror(input) || ferror(output) || bytes_written != size)
        error = 1;

    fclose(input);

    if (fclose(output) != 0)
        error = 1;

    if (error)
    {
        fprintf(stderr, "Conversion failed. Check available disk space.\n");
        remove(destination.c_str());
        return 1;
    }

    printf("Created: %s\n", destination.c_str());
    printf("Array: %s\n", name);
    printf("Size: %" PRIu64 " bytes\n", size);

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        fprintf(
            stderr,
            "Usage: %s <input> <output.c> <array_name>\n"
            "Only the output filename is used. Files are saved in ./Output/.\n",
            argv[0]
        );
        return 1;
    }

    if (!is_valid_name(argv[3]))
    {
        fprintf(
            stderr,
            "Invalid array name. Use only letters, digits, and underscores.\n"
            "The name cannot start with a digit.\n"
        );
        return 1;
    }

    return extract_hex(argv[1], argv[2], argv[3]);
}