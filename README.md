# Huffman File Compressor (C++)

A **lossless file compression and decompression tool** implemented in **C++** using the **Huffman Coding Algorithm**. This project compresses text files by assigning shorter binary codes to frequently occurring characters, reducing storage space while preserving the original data.

---

## Features

- Lossless compression and decompression
- Huffman Coding using Greedy Algorithm
- Binary file encoding and decoding
- Huffman Tree construction using a Min Heap (Priority Queue)
- Tree serialization and deserialization
- Handles empty files and single-character files
- Uses modern C++ features (`shared_ptr`, STL)
- Cross-platform support (Windows, Linux, macOS)

---

## Project Structure

```
huffman-compressor-cpp/
│
├── src/
│   ├── main.cpp
│   ├── huffman.cpp
│   ├── Huffman.h
│   └── huffman.hpp
│
├── sample/
│   └── test.txt
│
├── CMakeLists.txt
├── README.md
└── .gitignore
```

---

## Technologies Used

- C++
- STL
- Priority Queue (Min Heap)
- Binary Trees
- Hash Maps
- Smart Pointers
- Binary File Handling
- Bit Manipulation

---

## Data Structures & Algorithms Used

- Greedy Algorithm (Huffman Coding)
- Binary Tree
- Priority Queue
- Depth First Search (DFS)
- Hash Map
- Binary File I/O
- Bit Manipulation

---

## How Huffman Coding Works

1. Read the input file.
2. Count the frequency of every character.
3. Insert all characters into a Min Heap.
4. Construct the Huffman Tree.
5. Generate Huffman Codes by traversing the tree.
6. Encode the input data into binary.
7. Store the serialized tree and compressed data.
8. During decompression, rebuild the tree and decode the binary data back to the original file.

---

# 🚀 Building the Project

## Method 1: Using VS Code (Recommended)

### Step 1: Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/huffman-compressor-cpp.git
```

### Step 2: Open the Project

Open **Visual Studio Code**

```
File → Open Folder → huffman-compressor-cpp
```

### Step 3: Install a C++ Compiler

Windows

- MinGW-w64

Linux

```bash
sudo apt install g++
```

macOS

```bash
brew install gcc
```

Verify installation

```bash
g++ --version
```

### Step 4: Open the Integrated Terminal

```
Terminal → New Terminal
```

### Step 5: Compile

Windows

```bash
g++ src/main.cpp src/huffman.cpp -o huffman.exe
```

Linux/macOS

```bash
g++ src/main.cpp src/huffman.cpp -o huffman
```

After successful compilation an executable will be created.

---

# ▶ Running the Project in VS Code

## Compress the Sample File

### Windows

```bash
.\huffman.exe compress sample/test.txt compressed.bin
```

### Linux/macOS

```bash
./huffman compress sample/test.txt compressed.bin
```

---

## Decompress the Sample File

### Windows

```bash
.\huffman.exe decompress compressed.bin decompressed.txt
```

### Linux/macOS

```bash
./huffman decompress compressed.bin decompressed.txt
```

---

# 📂 Compress Any Local File

You are **not limited to the sample file**.

You can compress **any text file** stored anywhere on your computer.

### Example 1

Suppose you have

```
C:\Users\Praneeth\Desktop\notes.txt
```

Run

```bash
.\huffman.exe compress "C:\Users\Praneeth\Desktop\notes.txt" notes.bin
```

---

### Example 2

Suppose the file is inside the project folder

```
essay.txt
```

Run

```bash
.\huffman.exe compress essay.txt essay.bin
```

---

### Linux/macOS Example

```bash
./huffman compress ~/Documents/notes.txt notes.bin
```

---

# 📂 Decompress Any Compressed File

Windows

```bash
.\huffman.exe decompress notes.bin recovered_notes.txt
```

Linux/macOS

```bash
./huffman decompress notes.bin recovered_notes.txt
```

The recovered file will contain exactly the same contents as the original file.

---

# 💻 Running from Command Prompt / Terminal

Open Command Prompt, PowerShell, or Terminal inside the project folder.

## Compress

Windows

```bash
huffman.exe compress sample/test.txt compressed.bin
```

Linux/macOS

```bash
./huffman compress sample/test.txt compressed.bin
```

---

## Decompress

Windows

```bash
huffman.exe decompress compressed.bin output.txt
```

Linux/macOS

```bash
./huffman decompress compressed.bin output.txt
```

---

# 📌 Command Format

## Compression

```
huffman compress <input_file> <compressed_file>
```

Example

```
huffman compress notes.txt notes.bin
```

---

## Decompression

```
huffman decompress <compressed_file> <output_file>
```

Example

```
huffman decompress notes.bin restored_notes.txt
```

---

# 📖 Example Workflow

Compile

```bash
g++ src/main.cpp src/huffman.cpp -o huffman
```

Compress

```bash
./huffman compress sample/test.txt compressed.bin
```

Output

```
Compressing sample/test.txt to compressed.bin...
Compression successful.
```

Decompress

```bash
./huffman decompress compressed.bin recovered.txt
```

Output

```
Decompressing compressed.bin to recovered.txt...
Decompression successful.
```

Compare

```
sample/test.txt
```

and

```
recovered.txt
```

Both files should be identical.

---

## Time Complexity

| Operation | Complexity |
|-----------|------------|
| Frequency Count | O(n) |
| Build Min Heap | O(k log k) |
| Build Huffman Tree | O(k log k) |
| Generate Codes | O(k) |
| Compression | O(n) |
| Decompression | O(n) |

Where

- **n** = Number of characters
- **k** = Number of unique characters

---

## Space Complexity

| Data Structure | Complexity |
|---------------|------------|
| Frequency Map | O(k) |
| Huffman Tree | O(k) |
| Priority Queue | O(k) |
| Huffman Codes | O(k) |

Overall Auxiliary Space: **O(k)**

---

## Future Improvements

- Calculate compression ratio
- Display compression statistics
- Folder compression
- GUI application
- Unicode support
- Canonical Huffman Coding
- Multi-threaded compression

---


## Author

**Praneeth Reddy**

24CS01056

B.Tech Computer Science and Engineering

Indian Institute of Technology Bhubaneswar

