#include <sstream>
#include <limits>
#include <iostream>
#include <vector>

#include "hashTable.h"
#include "doublList.h"


using namespace std;

void commandSet(HeadDouble* list, OpenAdressingHashTable* table, string& x, string& y) {
    auto isX = searchOpenAdressingHashTable(*table,  x);
    string listVal = string() + x +  " " + y;
    if (get<0>(isX)) {
        string oldListVal = string() + get<1>(isX) + " " + get<2>(isX);
        deleteValueDouble(*list, oldListVal);
        addHeadDouble(*list, listVal);
        openAdressingInsertHashTable(x, y, *table);
    }
    else if (table->capacity == table->size) {
        string tailVal = list->tail->student;
        stringstream ss(tailVal);
        string keyToDelete, valueToDelete;
        ss >> keyToDelete >> valueToDelete;

        deleteTailDouble(*list);
        openAdressingDeleteHashTable(*table, keyToDelete);
        openAdressingInsertHashTable(x, y, *table);
        addHeadDouble(*list, listVal);
    }
    else {
        openAdressingInsertHashTable(x, y, *table);
        addHeadDouble(*list, listVal);
    }
}

string commandGet(HeadDouble* list, OpenAdressingHashTable* table, string& x) {
    auto isX = searchOpenAdressingHashTable(*table,  x);
    if (get<0>(isX)) {
        string listVal = string() + get<1>(isX) + " " + get<2>(isX);
        deleteValueDouble(*list, listVal);
        addHeadDouble(*list, listVal);
        return get<2>(isX);
    } else {
        return "-1";
    }
}

int main() {
    int q, cap, type, count;
    string line, command, x, y;
    vector<string> getY;
    cout << "Введите ёмкость таблицы: ";
    cin >> cap;
    auto table = createOpenAdressing(cap);
    auto list =createFirstListDouble();
    cout << "Введите Q: ";
    cin >> q;
    cout << "Виды работы программы:" << endl;
    cout << "1 - Ввод всех команд в одной строке, без логов (вывод только GET)" << endl;
    cout << "2 - Ввод всех команд в одной строке с логами (Вывод состояния LRU кэша)" << endl;
    cout << "3 - Ввод всех постепенно с логами" << endl;
    cin >> type;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (type == 1 || type == 2) {
        cout << "Введите последовательность команд:" << endl;
        getline(cin, line);
        count = 0;
        stringstream ss(line);
        while (ss >> command && count < q) {
            if (command == "SET" || command == "set") {
                ss >> x;
                ss >> y;
                commandSet(list, table, x, y);
                if (type == 2) {
                    cout << "SET " << x << " " << y << " : ";
                    printDouble(*list);
                    cout << endl;
                }
                count += 1;
            }
            if (command == "GET" || command == "get") {
                ss >> x;
                string strGetY = commandGet(list, table, x);
                if (type == 2) {
                    cout << "GET " << x << " : " << strGetY << " (";
                    printDouble(*list);
                    cout << ")" << endl;
                } else {
                    getY.push_back(strGetY);
                }
                count += 1;
            }
        }
        if (type == 1) {
            for (auto y1 : getY) {
                cout << y1 << " ";
            }
        }
        return 0;
    } if (type == 3) {
        for (int i = 0; i < q ;i++) {
            cout << "Введите команду " << i + 1 << ": " << endl;
            getline(cin, line);
            stringstream ss(line);
            ss >> command;
            if (command == "SET" || command == "set") {
                ss >> x;
                ss >> y;
                commandSet(list, table, x, y);
                cout << "SET " << x << " " << y << " : ";
                printDouble(*list);
                cout << endl;
            } else if (command == "GET" || command == "get") {
                ss >> x;
                cout << "GET " << x << " : " << commandGet(list, table, x) << " (";
                printDouble(*list);
                cout << ")" << endl;
            } else {
                cout << "Команда не распознана, повторите ввод " << endl;
                i--;
            }
        }
        return 0;
    }
        cout << "Ошибка, неверный тип данных" << endl;
}

// SET 1 2 SET 2 3 SET 1 5 SET 4 5 SET 6 7 GET 4 SET 1 2 GET 3