#include "set.h"
#include "hashTable.h"

using namespace std;

struct Set {
    OpenAdressingHashTable* table;
};

Set* createSet() {
    Set* set = new Set;
    set -> table = createOpenAdressing(5);
    return set;
}

void destroySet(Set* set) {
    if (set) {
        destroyOpenAdressingHashTable(set->table);
    }
}

bool setAdd(Set* set,const string& key) {
    if (key.empty()) return false;
    return openAdressingInsertHashTable(key, "/0", *set->table);
}

bool setDel(Set* set, const string& key) {
    if (key.empty() || !set->table) return false;
    return openAdressingDeleteHashTable(*set->table, key);
}

tuple<bool, string, string> setAt(Set* set, const string& key) {
    if (key.empty() || !set->table) return make_tuple(false, key, "/0");
    return searchOpenAdressingHashTable(*set->table, key);
}

void prinSet(Set* set) {
    if (!set->table) return;

    cout << "{";
    bool firstElement = true;

    OpenAdressingHashTable* hash = set->table;

    for (int i = 0; i < hash->capacity; i++) {
        if (!hash->table[i].isNull && !hash->table[i].isDelete) {
            if (!firstElement) {
                cout << ", ";
            }
            cout << hash->table[i].key;
            firstElement = false;
        }
    }
    cout << "}" << endl;
}

vector<string> setGetAllElements(Set* set) {
    vector<string> elements;
    if (!set || !set->table) return elements;

    OpenAdressingHashTable* hash = set->table;

    for (int i = 0; i < hash->capacity; i++) {
        if (!hash->table[i].isNull && !hash->table[i].isDelete) {
            elements.push_back(hash->table[i].key);
        }
    }
    return elements;
}
