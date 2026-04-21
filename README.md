# Huffman File Compression using C++

## Overview
This program demonstrates a lossless compression algorithm that assigns shorter binary codes to frequently occurring characters, effectively reducing the file size without any loss of data.

## How Huffman Coding Works
Huffman coding evaluates the frequency of each character in a given text. It then builds a binary tree using a priority queue. Characters that appear more often are placed closer to the root, naturally receiving shorter binary codes, whereas less frequent characters are placed further away, receiving longer codes.

## Features
- Lossless compression and decompression
- Generates and displays a Huffman encode table
- Outputs compressed binary files
- Rebuilds original text perfectly from compressed binaries

## Technologies Used
- C++
- Standard Template Library (STL)
- Data Structures: Binary Trees, Min-Heaps (Priority Queue), Unordered Maps

## How to Run the Program
1. Compile the program using a C++ compiler:
   ```bash
   g++ huffman_compressor.cpp -o huffman_compressor
   ```
2. Run the executable:
   ```bash
   ./huffman_compressor
   ```
3. When prompted, enter the name of the file you want to compress (e.g., `input_sample.txt`), or just press Enter to use the default `input_sample.txt`.

## Example Output
```
Reading input file...
Calculating character frequencies...
Building Huffman Tree...
Generating Huffman Codes...

--- Huffman Code Table ---
e : 000
  : 001
s : 010
...
--------------------------

Compression completed successfully.
Reading compressed file for decompression...
Decompression completed successfully.
```

## Future Improvements
- Support for compressing entire directories
- Adding a GUI for user-friendly operation
- Enhanced error handling for malformed files