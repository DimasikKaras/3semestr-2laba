#include <iostream>
#include <map>
#include <vector>
#include <limits>
#include <algorithm>
#include "hashTable.h"

using namespace std;

string fromR, toR;
vector<pair<string, size_t>> bestPath;
size_t minPing = numeric_limits<size_t>::max();

void findRoute(OpenAdressingHashTable& table, const string& current, const string& target,
               vector<pair<string, size_t>> currentPath, size_t currentPing) {

    if (current == target) {
        if (currentPing < minPing) {
            minPing = currentPing;
            bestPath = currentPath;
        }
        return;
    }

    auto searchResult = searchOpenAdressingHashTable(table, current);

    if (!get<0>(searchResult)) {
        return;
    }

    vector<pair<string, size_t>> routes = get<2>(searchResult);

    for (const auto& route : routes) {
        string nextServer = route.first;
        size_t routePing = route.second;

        bool visited = false;
        for (const auto& step : currentPath) {
            if (step.first == nextServer) {
                visited = true;
                break;
            }
        }

        if (!visited) {
            vector<pair<string, size_t>> newPath = currentPath;
            newPath.emplace_back(nextServer, routePing);

            findRoute(table, nextServer, target, newPath, currentPing + routePing);
        }
    }
}

void searchRout(OpenAdressingHashTable& table, const string& from, const string& to) {
    bestPath.clear();
    minPing = numeric_limits<size_t>::max();

    vector<pair<string, size_t>> startPath;
    startPath.emplace_back(from, 0);

    cout << "Поиск маршрута из " << from << " в " << to << "..." << endl;

    findRoute(table, from, to, startPath, 0);

    if (minPing != numeric_limits<size_t>::max()) {
        cout << "Маршрут с минимальной задержкой найден!" << endl;
        cout << "Общая задержка: " << minPing << " мс" << endl;
        cout << "Путь: ";

        cout << from;
        for (const auto& step : bestPath) {
            if (step.first != from) {
                cout << " -> " << step.first;
            }
        }
        cout << endl;

        cout << "Детали задержек:" << endl;
        cout << from;
        for (size_t i = 1; i < bestPath.size(); i++) {
            cout << " -(" << bestPath[i].second << "ms)-> " << bestPath[i].first;
        }
        cout << endl;
    } else {
        cout << "Маршрут из " << from << " в " << to << " не найден!" << endl;
    }
}

int main() {
    auto table = createOpenAdressing(11);
    string from, to;
    size_t ping;

    cout << "Введите пути и задержки в формате: <сервер_отправления сервер_назначения задержка>" << endl;
    cout << "Пример: A B 10" << endl;
    cout << "Для завершения ввода введите 'stop': " << endl;

    while (true) {
        cin >> from;
        if (from == "stop" || from == "STOP") break;
        cin >> to;
        cin >> ping;

        if (openAdressingInsertHashTable(from, to, ping, *table)) {
            cout << "Маршрут " << from << " -> " << to << " (" << ping << "ms) добавлен" << endl;
        } else {
            cout << "Ошибка при добавлении маршрута!" << endl;
        }

        cout << "Введите следующий маршрут или 'stop': " << endl;
    }

    cout << "\nВведите начальный и конечный сервер для поиска маршрута: " << endl;
    cin >> fromR >> toR;

    cout << "\n=== ТЕКУЩАЯ ХЕШ-ТАБЛИЦА ===" << endl;
    printOpenAdressingHashTable(*table);

    cout << "\n=== ПОИСК МАРШРУТА ===" << endl;
    searchRout(*table, fromR, toR);
    char continueSearch;
    cout << "\nХотите найти другой маршрут? (y/n): ";
    cin >> continueSearch;

    while (continueSearch == 'y' || continueSearch == 'Y') {
        cout << "Введите начальный и конечный сервер: " << endl;
        cin >> fromR >> toR;
        searchRout(*table, fromR, toR);

        cout << "\nХотите найти другой маршрут? (y/n): ";
        cin >> continueSearch;
    }

    cout << "Завершение работы..." << endl;
    destroyOpenAdressingHashTable(table);

    return 0;
}
