#include <iostream>
#include "hashTable.h"
#include "huffman.h"

using namespace std;

int main() {
    string text;
    cout << "Введите строку для сжатия: ";
    getline(cin, text);

    if (text.empty()) {
        cout << "Пустая строка!\n";
        return 1;
    }

    auto* freqTable = createOpenAdressing(11);
    HuffmanNode* root = nullptr;

    cout << "\nСжатие...\n";
    string encoded = encode(text, *freqTable, root);

    cout << "Исходная строка: " << text << endl;
    cout << "Длина: " << text.length() << " символов\n";
    cout << "Закодированная: " << encoded << endl;
    cout << "Длина в битах: " << encoded.length() << endl;

    cout << "\nКоды Хаффмана (из хэш-таблицы):\n";
    for (int i = 0; i < freqTable->capacity; ++i) {
        if (!freqTable->table[i].isNull && !freqTable->table[i].isDelete) {
            string key = freqTable->table[i].key;
            string code = freqTable->table[i].value;
            cout << "'" << key << "': " << code << endl;
        }
    }

    string decoded = decode(encoded, root);
    cout << "\nРаскодированная: " << decoded << endl;

    cout << "\nХэш-таблица (символ → код):\n";
    printOpenAdressingHashTable(*freqTable);

    destroyHuffmanTree(root);
    destroyOpenAdressingHashTable(freqTable);

    return 0;
}