cmake_minimum_required(VERSION 3.10)
project(HuffmanCompressor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add include directory
include_directories(src)

# Add the executable
add_executable(huffman
    src/main.cpp
    src/Huffman.cpp
)
