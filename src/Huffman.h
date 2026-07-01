#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <memory>
#include <cstdint>

// Node for Huffman Tree
struct Node {
    char data;
    unsigned int freq;
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;

    Node(char data, unsigned int freq) : data(data), freq(freq), left(nullptr), right(nullptr) {}
};

// Compare struct for priority queue (Min-Heap)
struct Compare {
    bool operator()(std::shared_ptr<Node> l, std::shared_ptr<Node> r) {
        return l->freq > r->freq;
    }
};

class Huffman {
private:
    std::shared_ptr<Node> root;
    std::unordered_map<char, std::string> huffmanCodes;
    
    // Core helper functions
    void generateCodesHelper(std::shared_ptr<Node> node, const std::string& str);
    void serializeTree(std::shared_ptr<Node> node, std::string& serializedData);
    std::shared_ptr<Node> deserializeTree(const std::string& serializedData, int& index);
    
public:
    Huffman();
    
    // Builds the tree and generates codes based on input file content
    void buildTreeAndCodes(const std::string& inputFilePath);
    
    // Compresses the input file to output file using generated codes
    bool compress(const std::string& inputFilePath, const std::string& outputFilePath);
    
    // Decompresses the input file to output file
    bool decompress(const std::string& inputFilePath, const std::string& outputFilePath);
};

#endif // HUFFMAN_H
