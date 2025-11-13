#ifndef INC_123_HASHTABLE_H
#define INC_123_HASHTABLE_H

#include<iostream>
#include<string>
#include <tuple>

struct HashTableNode {
    std::string value;
    std::string key;
    bool isDelete;
    bool isNull;
};

struct OpenAdressingHashTable {
    HashTableNode* table;
    int capacity;
    int size;
};

std::tuple<bool, std::string, std::string> searchOpenAdressingHashTable(OpenAdressingHashTable& table, const std::string& key);
int HashFun(const std::string& str, const int& cap);
OpenAdressingHashTable* createOpenAdressing(const int& cap);
void printOpenAdressingHashTable(OpenAdressingHashTable& table);
bool openAdressingInsertHashTable(const std::string& key,const std::string& value, OpenAdressingHashTable& table);
// bool openAdressingRehashHashTable(OpenAdressingHashTable& table);
bool openAdressingDeleteHashTable(OpenAdressingHashTable& table, const std::string& key);
void destroyOpenAdressingHashTable(OpenAdressingHashTable* table);

#endif //INC_123_HASHTABLE_H