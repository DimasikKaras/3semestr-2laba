#include <iostream>
#include "avlTree.h"

using namespace std;

NodeAvlTree* createNode(int key, HuffmanNode* huffNode) {
    auto newNode = new NodeAvlTree;
    newNode->key = key;
    newNode->huffNode = huffNode;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->height = 1;
    return newNode;
}

void destroyAvlTree(NodeAvlTree* node) {
    if (node) {
        destroyAvlTree(node->left);
        destroyAvlTree(node->right);
        delete node;
    }
}

int getHeight(NodeAvlTree* node) {
    if (node != nullptr) return node->height;
    return 0;
}

int getBalance(NodeAvlTree* node) {
    if (node != nullptr) return getHeight(node->left) - getHeight(node->right);
    return 0;
}

void updateHeight(NodeAvlTree* node) {
    if (node) {
        node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }
}

NodeAvlTree* rotateRight(NodeAvlTree* y) {
    NodeAvlTree* x = y->left;
    NodeAvlTree* T2 = x->right;

    x->right = y;
    y->left = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

NodeAvlTree* rotateLeft(NodeAvlTree* x) {
    NodeAvlTree* y = x->right;
    NodeAvlTree* T2 = y->left;

    y->left = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

NodeAvlTree* balanceNode(NodeAvlTree* node) {
    if (!node) return node;

    updateHeight(node);
    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0) {
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0) {
        return rotateLeft(node);
    }

    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

NodeAvlTree* addValue(NodeAvlTree* node, int key, HuffmanNode* huffNode) {
    if (!node) {
        return createNode(key, huffNode);
    }

    if (key < node->key) {
        node->left = addValue(node->left, key, huffNode);
    } else if (key > node->key) {
        node->right = addValue(node->right, key, huffNode);
    } else {
        return node;
    }
    return balanceNode(node);
}

NodeAvlTree* findMin(NodeAvlTree* node) {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

NodeAvlTree* deleteValue(NodeAvlTree* root, int key) {
    if (!root) return root;

    if (key < root->key) {
        root->left = deleteValue(root->left, key);
    } else if (key > root->key) {
        root->right = deleteValue(root->right, key);
    } else {
        if (!root->left || !root->right) {
            NodeAvlTree* temp = root->left ? root->left : root->right;

            if (!temp) {
                temp = root;
                root = nullptr;
            } else {
                *root = *temp;
            }
            delete temp;
        } else {
            NodeAvlTree* temp = findMin(root->right);
            root->key = temp->key;
            root->huffNode = temp->huffNode;
            root->right = deleteValue(root->right, temp->key);
        }
    }

    if (!root) return root;

    return balanceNode(root);
}

void printAvlTree(NodeAvlTree* root, const string& prefix, bool isLeft) {
    if (root == nullptr) return;

    cout << prefix;
    cout << (isLeft ? "├──" : "└──");
    cout << root->key << " (freq: " << root->huffNode->freq << ")" << endl;

    string newPrefix = prefix + (isLeft ? "│   " : "    ");

    printAvlTree(root->right, newPrefix, true);
    printAvlTree(root->left, newPrefix, false);
}