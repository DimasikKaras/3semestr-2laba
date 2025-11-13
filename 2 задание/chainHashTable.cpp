#include <vector>

#include "hashTable.h"

using namespace std;

ChainHashTable* createChainHashTable(const int& cap) {
    auto table = new ChainHashTable;
    table -> capacity = cap;
    table -> size = 0;

    table -> table = new ChainHashTableNode[cap];
    for (int i = 0; i < cap; i++) {
        table->table[i].list = nullptr;
    }
    return table;
}

bool chainHashTableInsert (const string& key, const string& value, ChainHashTable* table) {
    if (value.empty() || key.empty()) return false;

    int h = HashFun(key, table->capacity);
    int index = h % table->capacity;

    if (table->table[index].list == nullptr) {
        table->table[index].list = createFirstList();
    }

    auto aboba = table->table[index].list->head;
    while (aboba != nullptr && aboba->key != key) {
        aboba = aboba -> next;
    }
    if (aboba != nullptr && aboba->key == key) {
        aboba->value = value;
        return true;
    }

    addHead(*table->table[index].list, key, value);
    table->size++;


    return true;
}

bool chainHashTableDelete(ChainHashTable* table, const string& key) {
    if (table == nullptr || key.empty()) return false;

    int index = HashFun(key, table->capacity) % table->capacity;

    if (table->table[index].list == nullptr) {
        return false;
    }
    if (deleteByKey(*table->table[index].list, key)) {
        table->size--;
        return true;
    }
    return false;
}

tuple<bool, string, string> chainHashTableSearch(ChainHashTable* table, const string& key) {
    if (table == nullptr || key.empty()) return make_tuple(false, key, "");

    int index = HashFun(key, table->capacity) % table->capacity;

    if (table->table[index].list == nullptr) return make_tuple(false, key, "");

    string value = searchByKey(*table->table[index].list, key);
    if (!value.empty()) return make_tuple(true, key, value);

    return make_tuple(false, key, "");
}

void chainHashTablePrint(ChainHashTable* table) {
    if (table == nullptr) return;
    cout << "Хэш функция с методом цепочек" << endl;
    cout << "Размер: " << table->size << "/" << table->capacity << endl;
    for (int i = 0; i < table->capacity; i++) {
        if (table->table[i].list == nullptr) {
            cout << "[" << i << "] [NULL]" << endl;
        } else {
            cout << "[" << i << "] ";
            print(*table->table[i].list);
        }
    }
}