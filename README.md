# Huffman Text Compression

A lossless file compression and decompression program implemented in **C (C11)** using the Huffman Coding algorithm.

This project builds a Huffman tree using a custom-implemented **minimum heap**, generates variable-length binary codes based on byte frequencies, and reconstructs the original file through decompression.

No external libraries are required.

## Features

- Lossless file compression and decompression.
- Huffman tree construction using a minimum heap.
- Byte-frequency analysis (all 256 possible byte values).
- Variable-length binary encoding.
- Support for text and binary files.
- Custom compressed file format.
- Byte-by-byte verification after decompression.
- Eight test cases covering different input types and sizes.
- Robustness testing against corrupted compressed files.

## Technologies

- **Language:** C11
- **Compiler:** GCC / MinGW
- **Development environment:** Visual Studio Code
- **Libraries:** Standard C library only
- **Data structures:** Binary minimum heap and binary tree

## Project Structure

```text
huffman-project/
│
├── README.md
│
├── codes sources/
│   ├── main.c
│   ├── huffman.c
│   └── huffman.h
│
├── tests/
│   ├── test1.txt
│   ├── test2.txt
│   ├── test3.txt
│   ├── test4.txt
│   ├── test5.txt
│   ├── test6.bin
│   ├── test7.txt
│   ├── test8.txt
│   ├── run_tests.sh
│   └── test_robustesse.c
│
└── Rapport_BOUKIOUD_AYA.pdf
```

## How the Algorithm Works

Huffman Coding is a lossless compression algorithm that assigns shorter binary codes to more frequent symbols and longer codes to less frequent symbols.

The implementation follows these steps:

### 1. Frequency Analysis

The program reads the input file and calculates the frequency of each possible byte value (0–255).

### 2. Minimum Heap Construction

Each byte with a non-zero frequency becomes a leaf node in a minimum heap.

The heap allows efficient selection of the two nodes with the smallest frequencies.

### 3. Huffman Tree Construction

The algorithm repeatedly:

1. Extracts the two nodes with the smallest frequencies.
2. Creates a new parent node.
3. Assigns the sum of their frequencies to the parent.
4. Inserts the parent back into the minimum heap.

This process continues until a single root node remains.

### 4. Code Generation

The Huffman tree is traversed to generate binary codes:

- Left branches represent `0`.
- Right branches represent `1`.

Each byte receives a unique prefix-free binary code.

### 5. Compression

The original bytes are replaced by their corresponding Huffman codes, which are packed into bytes and written to a compressed binary file.

### 6. Decompression

The decoder reconstructs the Huffman tree using the frequency information stored in the compressed file and decodes the binary data.

The decompressed output is then compared byte by byte with the original file to verify correctness.

## Compilation

A C compiler such as GCC or MinGW is required.

Open a terminal in the project root directory.

Compile using:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 "codes sources/main.c" "codes sources/huffman.c" -o Huffman
```

On Windows, this generates:

```text
Huffman.exe
```

## Execution

On Windows (PowerShell or CMD):

```bash
.\Huffman.exe
```

On Linux or macOS:

```bash
./Huffman
```

The program displays a menu allowing the user to select one of the eight test files (1–8), or enter 0 to exit.

The program searches for the test directory in the current working directory and its parent directory.

## Testing

The project includes eight test files covering different scenarios:

| Test | Description |
|---|---|
| test1.txt | Single character repeated 10 times |
| test2.txt | Varied text with CRLF line endings |
| test3.txt | Multiline text (397 bytes) |
| test4.txt | Empty file |
| test5.txt | Special characters, UTF-8 and symbols |
| test6.bin | Binary file containing all 256 byte values, repeated four times |
| test7.txt | Two distinct characters (2,000 bytes) |
| test8.txt | Large file (approximately 1 MB) |

### Running the Test Suite

The test script uses a shell environment and the `cmp` command to compare original and decompressed files.

From the project root, using Git Bash or another compatible shell:

```bash
sh tests/run_tests.sh ./Huffman
```

### Decoder Robustness Test

Compile the robustness test:

```bash
gcc -std=c11 -Wall -Wextra "codes sources/huffman.c" tests/test_robustesse.c -o test_robustesse
```

Run it:

```bash
./test_robustesse
```

## Compressed File Format

The compressed file uses a custom binary format consisting of the following sections:

| Section | Size | Description |
|---|---:|---|
| Signature | 4 bytes | `HUF1` |
| Original size | 8 bytes | Unsigned 64-bit integer |
| Frequency table | 1,024 bytes | 256 unsigned 32-bit frequencies |
| Encoded data | Variable | Concatenated Huffman codes |

The encoded bits are written most-significant-bit first, with the final byte padded with zeros when necessary.

The header has a fixed size of **1,036 bytes**.

Consequently, very small files may become larger after compression because of the header overhead.

## Generated Files

During execution, the program generates:

- `compressed.bin` — the compressed binary file.
- `decompressed.txt` — the decompressed output file.

These files are overwritten on subsequent executions.

## Known Limitations

- The entire input file is loaded into memory.
- Frequencies are stored using 32-bit unsigned values, limiting supported file sizes.
- The binary header uses the machine's native byte order, making the format non-portable to big-endian systems.
- No checksum is included, so certain modifications to compressed data may not be detected.

## Author

Individual Computer Engineering project.