#include <string>
#include <vector>
#include <iostream>
#include <unordered_map>
#include  "stack.h"
using namespace std;

vector<string> tasks;
unordered_map<string, vector<string>> dependencies;
unordered_map<string, int> inDegree;


void addDependency(const string& dependent, const string& dependency) {
    dependencies[dependency].push_back(dependent);
    inDegree[dependent]++;
}

void initializeInDegrees() {
    for (const auto& task : tasks) {
        if (inDegree.find(task) == inDegree.end()) {
            inDegree[task] = 0;
        }
    }
}

bool canCompleteAllTasks() {
    initializeInDegrees();

    Stack* stack = nullptr;
    int completedCount = 0;

    for (const auto& task : tasks) {
        if (inDegree[task] == 0) {
            push(stack, task);
        }
    }

    while (!isEmpty(stack)) {
        string current = pop(stack);
        completedCount++;

        if (dependencies.find(current) != dependencies.end()) {
            for (const auto& dependent : dependencies[current]) {
                inDegree[dependent]--;
                if (inDegree[dependent] == 0) {
                    push(stack, dependent);
                }
            }
        }
    }

    while (!isEmpty(stack)) {
        pop(stack);
    }

    return completedCount == tasks.size();
}

vector<string> getExecutionOrder() {
    initializeInDegrees();
    vector<string> order;
    Stack* stack = nullptr;

    unordered_map<string, int> tempInDegree = inDegree;

    for (const auto& task : tasks) {
        if (tempInDegree[task] == 0) {
            push(stack, task);
        }
    }

    while (!isEmpty(stack)) {
        string current = pop(stack);
        order.push_back(current);

        if (dependencies.find(current) != dependencies.end()) {
            for (const auto& dependent : dependencies[current]) {
                tempInDegree[dependent]--;
                if (tempInDegree[dependent] == 0) {
                    push(stack, dependent);
                }
            }
        }
    }

    while (!isEmpty(stack)) {
        pop(stack);
    }

    return order;
}


int main() {
    cout << "Введите задачи, для прекращения введите stop:" << endl;
    while (true) {
        string task;
        cin >> task;
        if (task == "stop") break;
        tasks.push_back(task);
    }
    cout << "Введите зависимости по примеру <зависимая задача> <задача от которой зависит>" << endl;

    while (true) {
        string dependent, dependency;
        cin >> dependent;
        if (dependent == "stop") break;
        cin >> dependency;

        bool depExists = false;
        bool dependentExists = false;

        for (const auto& task : tasks) {
            if (task == dependency) depExists = true;
            if (task == dependent) dependentExists = true;
        }

        if (!depExists || !dependentExists) {
            cout << "Ошибка: одна из задач не найдена в списке!" << endl;
            continue;
        }

        addDependency(dependent, dependency);
        cout << "Добавлена зависимость: " << dependent << " зависит от " << dependency << endl;
    }

    cout << "\nИнформация о зависимостях:" << endl;
    for (const auto& task : tasks) {
        cout << "Задача " << task << " зависит от: ";
        bool hasDependencies = false;

        for (const auto& dep_pair : dependencies) {
            for (const auto& dependent : dep_pair.second) {
                if (dependent == task) {
                    cout << dep_pair.first << " ";
                    hasDependencies = true;
                }
            }
        }

        if (!hasDependencies) {
            cout << "нет зависимостей";
        }
        cout << endl;
    }

    if (canCompleteAllTasks()) {
        cout << "\nВозможно выполнить все задачи!" << endl;

        vector<string> order = getExecutionOrder();
        cout << "Порядок выполнения задач:" << endl;
        for (int i = 0; i < order.size(); i++) {
            cout << i + 1 << ". " << order[i] << endl;
        }
    } else {
        cout << "\nНевозможно выполнить все задачи! Обнаружены циклические зависимости." << endl;
    }



    return 0;
}
