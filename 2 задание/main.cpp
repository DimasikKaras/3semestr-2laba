#include <iostream>
#include <sstream>
#include "hashTable.h"
#include "set.h"

using namespace std;

void printHashTableMenu() {
    cout << "Для добавления элемента введите add <key> <value>" << endl;
    cout << "Для удаления элемента введите dell <key> " << endl;
    cout << "Для нахождения элемента введите search <key> " << endl;
    cout << "Для вывода таблицы введите print" << endl;
    cout << "Для выхода введите exit" << endl;
}
void printSetMenu() {
    cout << "Для добавления элемента введите add <value>" << endl;
    cout << "Для удаления элемента введите dell <value> " << endl;
    cout << "Для нахождения элемента введите search <value> " << endl;
    cout << "Для вывода таблицы введите print" << endl;
    cout << "Для выхода введите exit" << endl;
}

int main() {
    int command;
    string commands, key, value;
    while (true) {
        cout << "Выбор структуры (структура автоматически создаётся при её выборе и автоматически удаляется при выходе из неё)" << endl;
        cout << "1 -> Хэш таблица с реализацией открытой адресации" << endl;
        cout << "2 -> Хэш таблица с реализацией цепочек" << endl;
        cout << "3 -> Множество" << endl;
        cout << "0 -> Выход" << endl;
        cin >> command;
        cin.ignore();
        switch (command) {
            case 1: {
                cout << "======== Выбрана хэщ таблица с реализацией открытой адресации ========" << endl;
                OpenAdressingHashTable* table = createOpenAdressing(3);
                printHashTableMenu();
                while (true) {
                    getline(cin, commands);
                    stringstream ss(commands);
                    ss >> commands;
                    if (commands == "add") {
                        ss >> key;
                        ss >> value;
                        if (openAdressingInsertHashTable(key, value, *table)) {
                            cout << "Элемент добавлен в таблицу" << endl;
                        } else cout << "Не получилось добавить элемент в таблицу" << endl;
                    } else if (commands == "dell") {
                        ss >> key;
                        auto q = searchOpenAdressingHashTable(*table, key);
                        if (openAdressingDeleteHashTable(*table, key)) {
                            cout << "Удалён ключ [" << key << "] со значением [" << get<2>(q) << "]" << endl;
                        } else cout << "Ключ[" << key << "] не найден" << endl;
                    } else if (commands == "search") {
                        ss >> key;
                        auto sear = searchOpenAdressingHashTable(*table, key);
                        if (get<0>(sear)) {
                            cout << "Найден ключ [" << get<1>(sear) << "] со значением [" << get<2>(sear) << "]" << endl;
                        } else cout << "Ключ [" << key << "] не найден";
                    } else if (commands == "print") {
                        printOpenAdressingHashTable(*table);
                    } else if (commands == "exit"){
                        destroyOpenAdressingHashTable(table);
                        break;
                    } else cout << "Команда не найдена, повторите ввод" << endl;
                }
                break;
            } case 2: {
                cout << "======== Выбрана хэщ таблица с реализацией цепочек ========" << endl;
                ChainHashTable* table = createChainHashTable(3);
                printHashTableMenu();
                while (true) {
                    getline(cin, commands);
                    stringstream ss(commands);
                    ss >> commands;
                    if (commands == "add") {
                        ss >> key;
                        ss >> value;
                        if (chainHashTableInsert(key, value, table)) {
                            cout << "Элемент добавлен в таблицу" << endl;
                        } else cout << "Не получилось добавить элемент в таблицу" << endl;
                    } else if (commands == "dell") {
                        ss >> key;
                        auto q = chainHashTableSearch(table, key);
                        if (chainHashTableDelete(table, key)) {
                            cout << "Удалён ключ [" << key << "] со значением [" << get<2>(q) << "]" << endl;
                        } else cout << "Ключ[" << key << "] не найден" << endl;
                    } else if (commands == "search") {
                        ss >> key;
                        auto sear = chainHashTableSearch(table, key);
                        if (get<0>(sear)) {
                            cout << "Найден ключ [" << get<1>(sear) << "] со значением [" << get<2>(sear) << "]" << endl;
                        } else cout << "Ключ [" << key << "] не найден";
                    } else if (commands == "print") {
                        chainHashTablePrint(table);
                    } else if (commands == "exit"){
                        destroyChainHashTable(table);
                        break;
                    } else cout << "Команда не найдена, повторите ввод" << endl;
                } break;
            }
            case 3: {
                cout << "======== Множество ========" << endl;
                Set* set = createSet();
                printHashTableMenu();
                while (true) {
                    getline(cin, commands);
                    stringstream ss(commands);
                    ss >> commands;
                    if (commands == "add") {
                        ss >> value;
                        if (setAdd(set, value)) {
                            cout << "Элемент добавлен в множество" << endl;
                        } else cout << "Не получилось добавить элемент в множество" << endl;
                    } else if (commands == "dell") {
                        ss >> value;
                        if (setDel(set, value)) {
                            cout << "Удалёно значение [" << value << "] из множества" << endl;
                        } else cout << "Значение [" << value << "] не найдено" << endl;
                    } else if (commands == "search") {
                        ss >> value;
                        auto sear = setAt(set, value);
                        if (get<0>(sear)) {
                            cout << "Найдено значение [" << get<1>(sear) << "] из множества" << endl;
                        } else cout << "Значение [" << value << "] не найдено" << endl;
                    } else if (commands == "print") {
                        prinSet(set);
                    } else if (commands == "exit"){
                        destroySet(set);
                        break;
                    } else cout << "Команда не найдена, повторите ввод" << endl;
                } break;
            }
            case 0: return 0;
            default: cout << "Команда не найдена" << endl;
        }
    }
}