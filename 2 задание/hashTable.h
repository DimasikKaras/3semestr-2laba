#ifndef INC_123_HASHTABLE_H
#define INC_123_HASHTABLE_H

#include<iostream>
#include<string>
#include <tuple>

#include "symplList.h"

const unsigned long base = 2166136261;
const unsigned long prime = 16777619;
const int primes[] = {5, 7, 11, 23, 47, 97, 197, 397, 797, 1597, 3203, 6421, 12853};

struct OpenAdressingHashTableNode {
    std::string value;
    std::string key;
    bool isDelete;
    bool isNull;
};

struct OpenAdressingHashTable {
    OpenAdressingHashTableNode* table;
    int capacity;
    int size;
};

struct ChainHashTableNode {
    HeadSimply* list;
};

struct ChainHashTable {
    ChainHashTableNode* table;
    int capacity;
    int size;
};


int HashFun(const std::string& str, const int& cap);



std::tuple<bool, std::string, std::string> searchOpenAdressingHashTable(OpenAdressingHashTable& table, const std::string& key);
OpenAdressingHashTable* createOpenAdressing(const int& cap);
void printOpenAdressingHashTable(OpenAdressingHashTable& table);
bool openAdressingInsertHashTable(const std::string& key,const std::string& value, OpenAdressingHashTable& table);
bool openAdressingRehashHashTable(OpenAdressingHashTable& table);
bool openAdressingDeleteHashTable(OpenAdressingHashTable& table, const std::string& key);
void destroyOpenAdressingHashTable(OpenAdressingHashTable* table);


ChainHashTable* createChainHashTable(const int& cap);
bool chainHashTableInsert (const std::string& key, const std::string& value, ChainHashTable* table);
bool chainHashTableDelete(ChainHashTable* table, const std::string& key);
std::tuple<bool, std::string, std::string> chainHashTableSearch(ChainHashTable* table, const std::string& key);
void chainHashTablePrint(ChainHashTable* table);
void destroyChainHashTable(ChainHashTable* table);

#endif //INC_123_HASHTABLE_H