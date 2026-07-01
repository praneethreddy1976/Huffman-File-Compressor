#include "Huffman.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <bitset>

Huffman::Huffman() : root(nullptr) {}

void Huffman::generateCodesHelper(std::shared_ptr<Node> node, const std::string& str) {
    if (!node) return;

    if (!node->left && !node->right) {
        huffmanCodes[node->data] = str;
    }

    generateCodesHelper(node->left, str + "0");
    generateCodesHelper(node->right, str + "1");
}

void Huffman::buildTreeAndCodes(const std::string& inputFilePath) {
    std::ifstream inFile(inputFilePath, std::ios::binary);
    if (!inFile.is_open()) {
        throw std::runtime_error("Could not open input file for reading.");
    }

    std::unordered_map<char, unsigned int> freqMap;
    char ch;
    while (inFile.get(ch)) {
        freqMap[ch]++;
    }
    inFile.close();

    // Edge case: empty file
    if (freqMap.empty()) {
        return;
    }

    std::priority_queue<std::shared_ptr<Node>, std::vector<std::shared_ptr<Node>>, Compare> pq;

    for (const auto& pair : freqMap) {
        pq.push(std::make_shared<Node>(pair.first, pair.second));
    }

    // Edge case: only one unique character
    if (pq.size() == 1) {
        std::shared_ptr<Node> singleNode = pq.top();
        pq.pop();
        root = std::make_shared<Node>('\0', singleNode->freq); // dummy root
        root->left = singleNode;
    } else {
        while (pq.size() != 1) {
            std::shared_ptr<Node> left = pq.top();
            pq.pop();
            
            std::shared_ptr<Node> right = pq.top();
            pq.pop();
            
            std::shared_ptr<Node> top = std::make_shared<Node>('\0', left->freq + right->freq);
            top->left = left;
            top->right = right;
            pq.push(top);
        }
        root = pq.top();
    }

    generateCodesHelper(root, "");
}

// Format: 1 for leaf node followed by 8 bits of char. 0 for internal node.
void Huffman::serializeTree(std::shared_ptr<Node> node, std::string& serializedData) {
    if (!node) return;

    if (!node->left && !node->right) {
        serializedData += '1';
        serializedData += node->data;
    } else {
        serializedData += '0';
        serializeTree(node->left, serializedData);
        serializeTree(node->right, serializedData);
    }
}

std::shared_ptr<Node> Huffman::deserializeTree(const std::string& serializedData, int& index) {
    if (index >= serializedData.size()) return nullptr;

    if (serializedData[index] == '1') {
        index++;
        char data = serializedData[index];
        index++;
        return std::make_shared<Node>(data, 0); // freq is not needed for decompression
    } else {
        index++;
        std::shared_ptr<Node> node = std::make_shared<Node>('\0', 0);
        node->left = deserializeTree(serializedData, index);
        node->right = deserializeTree(serializedData, index);
        return node;
    }
}

bool Huffman::compress(const std::string& inputFilePath, const std::string& outputFilePath) {
    // 1. Build frequency map and Huffman Tree
    buildTreeAndCodes(inputFilePath);

    // 2. Open input and output files
    std::ifstream inFile(inputFilePath, std::ios::binary);
    std::ofstream outFile(outputFilePath, std::ios::binary);

    if (!inFile.is_open() || !outFile.is_open()) {
        return false;
    }

    // 3. Serialize Tree and write to output
    std::string serializedTree = "";
    if (root) {
        serializeTree(root, serializedTree);
    }
    
    // Write size of serialized tree to separate it from data
    uint32_t treeSize = serializedTree.size();
    outFile.write(reinterpret_cast<const char*>(&treeSize), sizeof(treeSize));
    outFile.write(serializedTree.c_str(), treeSize);

    // 4. Encode data and write bit by bit
    char inChar;
    unsigned char bitBuffer = 0;
    int bitCount = 0;
    
    // To handle padded bits at the end, we need to store total characters or padding size
    // We will store the number of padding bits at the very beginning of the data section
    // For now, we write a placeholder byte and will seek back to it.
    std::streampos paddingPos = outFile.tellp();
    char paddingBits = 0;
    outFile.write(&paddingBits, 1);

    while (inFile.get(inChar)) {
        std::string code = huffmanCodes[inChar];
        for (char bitChar : code) {
            bitBuffer = (bitBuffer << 1) | (bitChar == '1' ? 1 : 0);
            bitCount++;
            
            if (bitCount == 8) {
                outFile.write(reinterpret_cast<const char*>(&bitBuffer), 1);
                bitBuffer = 0;
                bitCount = 0;
            }
        }
    }

    // Handle remaining bits
    if (bitCount > 0) {
        paddingBits = 8 - bitCount;
        bitBuffer = bitBuffer << paddingBits;
        outFile.write(reinterpret_cast<const char*>(&bitBuffer), 1);
        
        // Write the padding bits to the placeholder
        outFile.seekp(paddingPos);
        outFile.write(&paddingBits, 1);
    }

    inFile.close();
    outFile.close();
    return true;
}

bool Huffman::decompress(const std::string& inputFilePath, const std::string& outputFilePath) {
    std::ifstream inFile(inputFilePath, std::ios::binary);
    std::ofstream outFile(outputFilePath, std::ios::binary);

    if (!inFile.is_open() || !outFile.is_open()) {
        return false;
    }

    // 1. Read serialized tree size
    uint32_t treeSize = 0;
    if (!inFile.read(reinterpret_cast<char*>(&treeSize), sizeof(treeSize))) {
        return true; // empty file case handled if this fails on a truly empty file
    }

    // 2. Read serialized tree and reconstruct
    std::string serializedTree(treeSize, '\0');
    inFile.read(&serializedTree[0], treeSize);
    
    int index = 0;
    root = deserializeTree(serializedTree, index);

    if (!root) {
        return true; // Nothing to decode
    }

    // 3. Read padding bits
    char paddingBits = 0;
    inFile.read(&paddingBits, 1);

    // 4. Decode bits back into characters
    std::shared_ptr<Node> curr = root;
    char byteRead;
    
    // Read the whole remaining file into memory or process byte by byte.
    // Need to handle padding at the very end.
    
    std::streampos currPos = inFile.tellg();
    inFile.seekg(0, std::ios::end);
    std::streampos endPos = inFile.tellg();
    inFile.seekg(currPos);
    
    size_t dataBytes = endPos - currPos;
    size_t bytesProcessed = 0;
    
    while (inFile.read(&byteRead, 1)) {
        bytesProcessed++;
        int validBitsInByte = (bytesProcessed == dataBytes) ? (8 - paddingBits) : 8;
        
        for (int i = 7; i >= 8 - validBitsInByte; --i) {
            int bit = (byteRead >> i) & 1;
            
            if (bit == 1) curr = curr->right;
            else curr = curr->left;
            
            if (!curr->left && !curr->right) {
                outFile.put(curr->data);
                curr = root;
            }
        }
    }

    inFile.close();
    outFile.close();
    return true;
}
