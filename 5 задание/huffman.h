#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
#include "hashTable.h"

struct HuffmanNode {
    char ch;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;
};

HuffmanNode* buildHuffmanTree(OpenAdressingHashTable& freqTable);
void generateCodes(HuffmanNode* node, const std::string& code, OpenAdressingHashTable& codeTable);
std::string encode(const std::string& text, OpenAdressingHashTable& freqTable, HuffmanNode*& root);
std::string decode(const std::string& encoded, HuffmanNode* root);
void destroyHuffmanTree(HuffmanNode* node);

#endif