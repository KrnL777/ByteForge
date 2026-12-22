# ByteForge

![Language](https://img.shields.io/badge/Language-C%2B%2B20-blue)
![Build](https://img.shields.io/badge/Build-CMake-064F8C)
![License](https://img.shields.io/badge/License-MIT-green)

> - ByteForge is a lightweight command-line utility written in C++20
> - that converts binary files into hexadecimal byte arrays.
> - Designed for developers who need to embed binary resources
> - directly into C++ applications.

## Features

> - Binary-to-hexadecimal conversion.
> - Custom array names.
> - Buffered file processing.
> - Large file support.
> - Automatic output directory creation.
> - Input and output validation.
> - Protection against accidental file overwrites.
> - No external library dependencies.

## Requirements

> - C++20 compatible compiler.
> - CMake 3.16 or higher.
> - Git (optional).

## Build

> - Clone the repository:

```bash
git clone https://github.com/KrnL777/ByteForge.git
cd ByteForge
```

> - Configure and build:

```bash
cmake -S . -B build
cmake --build build --config Release
```

## Usage

```bash
ByteForge <input_file> <output_file> <array_name>
```

### Example

```bash
ByteForge image.png image.h ImageData
```

> - The generated file will be saved in:

```text
Output/image.h
```

### Generated Output

```cpp
inline unsigned char ImageData[8] = {
    0x89, 0x50, 0x4E, 0x47,
    0x0D, 0x0A, 0x1A, 0x0A
};
```

## Project Structure

```text
ByteForge/
├── Src/
│   └── main.cpp
├── CMakeLists.txt
├── .gitignore
├── LICENSE
└── README.md
```

## Use Cases

> - Embedded binary resources.
> - Image and font embedding.
> - Binary data representation.
> - C++ application development.
> - Reverse engineering research.

## License

> - This project is licensed under the MIT License.
> - See the [LICENSE](LICENSE) file for details.

## Author

> - Developed by [KrnL777](https://github.com/KrnL777).
