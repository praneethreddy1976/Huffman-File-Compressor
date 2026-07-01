#include "Huffman.h"
#include <iostream>
#include <string>

void printUsage() {
    std::cout << "Usage:" << std::endl;
    std::cout << "  huffman compress <input_file> <compressed_file>" << std::endl;
    std::cout << "  huffman decompress <compressed_file> <output_file>" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printUsage();
        return 1;
    }

    std::string mode = argv[1];
    std::string inputFile = argv[2];
    std::string outputFile = argv[3];

    Huffman huffman;

    if (mode == "compress") {
        std::cout << "Compressing " << inputFile << " to " << outputFile << "..." << std::endl;
        if (huffman.compress(inputFile, outputFile)) {
            std::cout << "Compression successful." << std::endl;
        } else {
            std::cerr << "Compression failed. Please check if the input file exists and is accessible." << std::endl;
            return 1;
        }
    } else if (mode == "decompress") {
        std::cout << "Decompressing " << inputFile << " to " << outputFile << "..." << std::endl;
        if (huffman.decompress(inputFile, outputFile)) {
            std::cout << "Decompression successful." << std::endl;
        } else {
            std::cerr << "Decompression failed. Please check if the compressed file exists and is accessible." << std::endl;
            return 1;
        }
    } else {
        std::cerr << "Invalid mode: " << mode << std::endl;
        printUsage();
        return 1;
    }

    return 0;
}
