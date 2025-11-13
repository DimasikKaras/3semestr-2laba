#ifndef AVLTREE_H
#define AVLTREE_H

#include <iostream>
#include <vector>
#include <string>
#include "huffman.h"  // для HuffmanNode

struct NodeAvlTree {
    int key;
    HuffmanNode* huffNode;
    NodeAvlTree* left;
    NodeAvlTree* right;
    int height;
};

NodeAvlTree* createNode(int key, HuffmanNode* huffNode);
NodeAvlTree* addValue(NodeAvlTree* node, int key, HuffmanNode* huffNode);
NodeAvlTree* deleteValue(NodeAvlTree* root, int key);
NodeAvlTree* findMin(NodeAvlTree* node);
void destroyAvlTree(NodeAvlTree* node);
void printAvlTree(NodeAvlTree* root, const std::string& prefix = "", bool isLeft = false);
int getHeight(NodeAvlTree* node);
int getBalance(NodeAvlTree* node);
void updateHeight(NodeAvlTree* node);

#endif