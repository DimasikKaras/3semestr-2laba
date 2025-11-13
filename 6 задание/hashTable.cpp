#include "hashTable.h"

#include <iostream>
#include <string>
#include <vector>
#include <tuple>
using namespace std;

const unsigned long base = 2166136261;
const unsigned long prime = 16777619;
const int primes[] = {11, 23, 47, 97, 197, 397, 797, 1597, 3203, 6421, 12853};

int HashFun(const string& str, const int& cap) {
    unsigned long hash = base;

    for (const auto& c : str) {
        hash ^= static_cast<unsigned char>(c);
        hash *= prime;
    }
    return hash % cap;
}

OpenAdressingHashTable* createOpenAdressing(const int& cap) {
    auto* table = new OpenAdressingHashTable;
    table->capacity = cap;
    table->size = 0;
    table->table = new HashTableNode[cap];

    for (int i = 0; i < cap; i++) {
        table->table[i].isNull = true;
        table->table[i].isDelete = false;
    }
    return table;
}

bool openAdressingInsertHashTable(const string& key, const string& value, const size_t& ping, OpenAdressingHashTable& table) {
    if (key.empty()) return false;

    int h = HashFun(key, table.capacity);
    for (int i = 0; i < table.capacity; i++) {
        int index = (h + i) % table.capacity;

        if (!table.table[index].isNull && !table.table[index].isDelete &&
            table.table[index].key == key) {
            table.table[index].value.emplace_back(value, ping);
            return true;
        }
    }

    if (static_cast<double>(table.size) / table.capacity >= 0.75) {
        if (!openAdressingRehashHashTable(table)) {
            return false;
        }
        h = HashFun(key, table.capacity);
    }

    for (int i = 0; i < table.capacity; i++) {
        int index = (h + i) % table.capacity;
        if (table.table[index].isDelete || table.table[index].isNull) {
            table.table[index].key = key;
            table.table[index].value.clear();
            table.table[index].value.emplace_back(value, ping);
            table.table[index].isNull = false;
            table.table[index].isDelete = false;
            table.size++;
            return true;
        }
    }

    return false;
}

bool openAdressingRehashHashTable(OpenAdressingHashTable& table) {
    if (table.table == nullptr) return false;

    vector<pair<string, vector<pair<string, size_t>>>> elements;

    for (int i = 0; i < table.capacity; i++) {
        if (!table.table[i].isNull && !table.table[i].isDelete) {
            elements.emplace_back(table.table[i].key, table.table[i].value);
        }
    }

    HashTableNode* oldTable = table.table;
    int oldCapacity = table.capacity;

    int newCap = 0;
    for (int prime : primes) {
        if (prime > table.capacity) {
            newCap = prime;
            break;
        }
    }

    if (newCap == 0) {
        newCap = table.capacity * 2;
    }

    table.table = new HashTableNode[newCap];
    table.capacity = newCap;
    table.size = 0;

    for (int i = 0; i < newCap; i++) {
        table.table[i].isNull = true;
        table.table[i].isDelete = false;
    }

    bool success = true;
    for (auto& el : elements) {
        for (auto& valuePair : el.second) {
            if (!openAdressingInsertHashTable(el.first, valuePair.first, valuePair.second, table)) {
                success = false;
                break;
            }
        }
        if (!success) break;
    }

    delete[] oldTable;
    return success;
}

bool openAdressingDeleteHashTable(OpenAdressingHashTable& table, const string& key) {
    if (key.empty() || table.table == nullptr) return false;
    int h = HashFun(key, table.capacity);
    for (int i = 0; i < table.capacity; i++) {
        int index = (h + i) % table.capacity;
        if (!table.table[index].isNull && !table.table[index].isDelete && table.table[index].key == key) {
            table.table[index].isDelete = true;
            table.size--;
            return true;
        }
    }
    return false;
}

void printOpenAdressingHashTable(OpenAdressingHashTable& table) {
    cout << "Хэш функция с методом открытой адресации" << endl;
    cout << "Размер: " << table.size << "/" << table.capacity << endl;
    for (int i = 0; i < table.capacity; i++) {
        if (table.table[i].isDelete) {
            cout << "[" << i << "] [DELETE] " << table.table[i].key << ">     ->    ";
            for (const auto& val : table.table[i].value) {
                cout << "<" << val.first << "," << val.second << "> ";
            }
            cout << endl;
        } else if (table.table[i].isNull) {
            cout << "[" << i << "] [NULL]" << endl;
        } else {
            cout << "[" << i << "] <" << table.table[i].key << ">     ->    ";
            for (const auto& val : table.table[i].value) {
                cout << "<" << val.first << "," << val.second << "> ";
            }
            cout << endl;
        }
    }
}

tuple<bool, string, vector<pair<string, size_t>>> searchOpenAdressingHashTable(OpenAdressingHashTable& table, const string& key) {
    if (key.empty() || table.table == nullptr) return make_tuple(false, key, vector<pair<string, size_t>>());

    int h = HashFun(key, table.capacity);
    for (int i = 0; i < table.capacity; i++) {
        int index = (h + i) % table.capacity;
        if (table.table[index].isNull && !table.table[index].isDelete) continue;
        if (!table.table[index].isNull && !table.table[index].isDelete && table.table[index].key == key)
            return make_tuple(true, table.table[index].key, table.table[index].value);
    }
    return make_tuple(false, key, vector<pair<string, size_t>>());
}

void destroyOpenAdressingHashTable(OpenAdressingHashTable* table) {
    if (table) {
        delete[] table->table;
        delete table;
    }
}