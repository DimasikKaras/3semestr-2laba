#include "huffman.h"
#include "avlTree.h"

using namespace std;

void destroyHuffmanTree(HuffmanNode* node) {
    if (node) {
        destroyHuffmanTree(node->left);
        destroyHuffmanTree(node->right);
        delete node;
    }
}

HuffmanNode* buildHuffmanTree(OpenAdressingHashTable& freqTable) {
    NodeAvlTree* avlRoot = nullptr;
    int id = 0;

    for (int i = 0; i < freqTable.capacity; ++i) {
        if (!freqTable.table[i].isNull && !freqTable.table[i].isDelete) {
            char ch = freqTable.table[i].key[0];
            int freq = stoi(freqTable.table[i].value);
            if (freq > 0) {
                HuffmanNode* node = new HuffmanNode;
                node->ch = ch;
                node->freq = freq;
                node->left = node->right = nullptr;
                int avlKey = freq * 100000 + id++;
                avlRoot = addValue(avlRoot, avlKey, node);
            }
        }
    }

    if (!avlRoot) return nullptr;

    while (true) {
        NodeAvlTree* min1Node = findMin(avlRoot);
        if (!min1Node) break;
        HuffmanNode* left = min1Node->huffNode;
        avlRoot = deleteValue(avlRoot, min1Node->key);

        NodeAvlTree* min2Node = findMin(avlRoot);
        if (!min2Node) {
            return left;
        }
        HuffmanNode* right = min2Node->huffNode;
        avlRoot = deleteValue(avlRoot, min2Node->key);
        
        HuffmanNode* parent = new HuffmanNode;
        parent->ch = '\0';
        parent->freq = left->freq + right->freq;
        parent->left = left;
        parent->right = right;
        
        int avlKey = parent->freq * 100000 + id++;
        avlRoot = addValue(avlRoot, avlKey, parent);
    }

    return findMin(avlRoot)->huffNode;
}


void generateCodes(HuffmanNode* node, const string& code, OpenAdressingHashTable& codeTable) {
    if (!node) return;
    if (node->ch != '\0') {
        string key(1, node->ch);
        openAdressingInsertHashTable(key, code.empty() ? "0" : code, codeTable);
        return;
    }
    generateCodes(node->left, code + "0", codeTable);
    generateCodes(node->right, code + "1", codeTable);
}

string encode(const string& text, OpenAdressingHashTable& freqTable, HuffmanNode*& root) {
    for (char c : text) {
        string key(1, c);
        auto [found, k, v] = searchOpenAdressingHashTable(freqTable, key);
        int freq = found ? stoi(v) + 1 : 1;
        openAdressingInsertHashTable(key, to_string(freq), freqTable);
    }
    
    root = buildHuffmanTree(freqTable);
    if (!root) return "";
    
    for (int i = 0; i < freqTable.capacity; ++i) {
        if (!freqTable.table[i].isNull) {
            freqTable.table[i].isDelete = true;
            freqTable.table[i].value = "";
        }
    }
    freqTable.size = 0;
    
    generateCodes(root, "", freqTable);
    
    string encoded;
    for (char c : text) {
        string key(1, c);
        auto [found, k, code] = searchOpenAdressingHashTable(freqTable, key);
        if (found) encoded += code;
    }
    return encoded;
}

string decode(const string& encoded, HuffmanNode* root) {
    string decoded;
    HuffmanNode* cur = root;
    for (char bit : encoded) {
        cur = (bit == '0') ? cur->left : cur->right;
        if (cur->ch != '\0') {
            decoded += cur->ch;
            cur = root;
        }
    }
    return decoded;
}