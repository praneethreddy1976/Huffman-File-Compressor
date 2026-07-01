#ifndef HUFFMAN_HPP
#define HUFFMAN_HPP

#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include <queue>
#include <cstdint>

// Node for the Huffman Tree
struct HuffmanNode {
    unsigned char data;
    uint64_t freq;
    std::shared_ptr<HuffmanNode> left;
    std::shared_ptr<HuffmanNode> right;

    HuffmanNode(unsigned char data, uint64_t freq) 
        : data(data), freq(freq), left(nullptr), right(nullptr) {}
};

// Comparator for the priority queue
struct CompareNode {
    bool operator()(const std::shared_ptr<HuffmanNode>& l, const std::shared_ptr<HuffmanNode>& r) {
        return l->freq > r->freq;
    }
};

class HuffmanCompressor {
public:
    void compress(const std::string& inputPath, const std::string& outputPath);
    void decompress(const std::string& inputPath, const std::string& outputPath);

private:
    std::unordered_map<unsigned char, std::string> huffmanCodes;
    std::shared_ptr<HuffmanNode> root;

    void calculateFrequencies(const std::string& inputPath, std::unordered_map<unsigned char, uint64_t>& frequencies, uint64_t& totalOriginalBytes);
    void buildHuffmanTree(const std::unordered_map<unsigned char, uint64_t>& frequencies);
    void generateCodes(std::shared_ptr<HuffmanNode> node, const std::string& str);
    void writeCompressedFile(const std::string& inputPath, const std::string& outputPath, const std::unordered_map<unsigned char, uint64_t>& frequencies, uint64_t totalOriginalBytes);
    void readCompressedFile(const std::string& inputPath, const std::string& outputPath);
};

#endif // HUFFMAN_HPP
