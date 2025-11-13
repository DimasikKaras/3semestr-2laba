#include "doublList.h"
#include <iostream>

using namespace std;

doubleList* createNodeDouble(const string& value, doubleList* next, doubleList* prev) {
    doubleList* newNode = new doubleList;
    newNode->student = value;
    newNode->next = next;
    newNode->prev = prev;
    return newNode;
}

HeadDouble* createFirstListDouble() {
    HeadDouble* newList = new HeadDouble;
    newList->head = nullptr;
    newList->tail = nullptr;
    newList->size = 0;
    return newList;
}

void destroyDouble(HeadDouble* list) {
    if (!list) return;

    doubleList* aboba = list -> head;
    while (aboba != nullptr) {
        doubleList* next = aboba->next;
        delete aboba;
        aboba = next;
    }
    delete list;
}

bool checkFillListDouble(HeadDouble& list) {
    return list.head == nullptr;
}

void addHeadDouble(HeadDouble& list, const string& value) {
    if (checkFillListDouble(list)) {
        list.head = list.tail = createNodeDouble(value, nullptr, nullptr);
        list.size += 1;
    } else {
        doubleList* newHead = createNodeDouble(value, list.head, nullptr);
        list.head->prev = newHead;
        list.head = newHead;
        list.size += 1;
    }
}

void addBackDouble(HeadDouble& list, const string& value) {
    if (checkFillListDouble(list)) {
        list.head = list.tail = createNodeDouble(value, nullptr, nullptr);
    } else {
        doubleList* newTail = createNodeDouble(value, nullptr, list.tail);
        list.tail->next = newTail;
        list.tail = newTail;
    }
}

void addAfterIndexDouble(HeadDouble& list, int index, const string& value) {
    if (checkFillListDouble(list)) {
        cout << "Список пустой" << endl;
        return;
    }

    doubleList* current = list.head;
    for (int i = 0; i < index && current != nullptr; i++) {
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Индекс превышает размер списка" << endl;
        return;
    }

    doubleList* newNode = createNodeDouble(value, current->next, current);
    if (current->next != nullptr) {
        current->next->prev = newNode;
    }
    current->next = newNode;

    if (current == list.tail) {
        list.tail = newNode;
    }
}

void addBeforeIndexDouble(HeadDouble& list, int index, const string& value) {
    if (checkFillListDouble(list)) {
        cout << "Список пустой" << endl;
        return;
    }

    if (index == 0) {
        addHeadDouble(list, value);
        return;
    }

    doubleList* current = list.head;
    for (int i = 0; i < index && current != nullptr; i++) {
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Индекс превышает размер списка" << endl;
        return;
    }

    doubleList* newNode = createNodeDouble(value, current, current->prev);
    current->prev->next = newNode;
    current->prev = newNode;

    if (current == list.head) {
        list.head = newNode;
    }
}

void deleteHeadDouble(HeadDouble& list) {
    if (checkFillListDouble(list)) {
        cout << "Список пустой" << endl;
        return;
    }

    doubleList* temp = list.head;
    list.head = list.head->next;

    if (list.head != nullptr) {
        list.head->prev = nullptr;
    } else {
        list.tail = nullptr;
    }

    delete temp;
}

void deleteTailDouble(HeadDouble& list) {
    if (checkFillListDouble(list)) {
        cout << "Список пустой" << endl;
        return;
    }

    doubleList* temp = list.tail;
    list.tail = list.tail->prev;

    if (list.tail != nullptr) {
        list.tail->next = nullptr;
    } else {
        list.head = nullptr;
    }

    delete temp;
    list.size-= 1;
}

void deleteAfterIndexDouble(HeadDouble& list, int index) {
    if (checkFillListDouble(list)) {
        cout << "Список пустой" << endl;
        return;
    }

    doubleList* current = list.head;
    for (int i = 0; i < index && current != nullptr; i++) {
        current = current->next;
    }

    if (current == nullptr || current->next == nullptr) {
        cout << "Индекс превышает размер списка" << endl;
        return;
    }

    doubleList* temp = current->next;
    current->next = temp->next;

    if (temp->next != nullptr) {
        temp->next->prev = current;
    } else {
        list.tail = current;
    }

    delete temp;
}

void deleteBeforeIndexDouble(HeadDouble& list, int index) {
    if (checkFillListDouble(list)) {
        cout << "Список пустой" << endl;
        return;
    }

    if (index == 0) {
        cout << "Нет элемента перед индексом 0" << endl;
        return;
    }

    doubleList* current = list.head;
    for (int i = 0; i < index && current != nullptr; i++) {
        current = current->next;
    }

    if (current == nullptr || current->prev == nullptr) {
        cout << "Нет элемента для удаления перед этим индексом" << endl;
        return;
    }

    doubleList* temp = current->prev;

    if (temp->prev != nullptr) {
        temp->prev->next = current;
    } else {
        list.head = current; // Если удаляем первый элемент
    }

    current->prev = temp->prev;
    delete temp;
}

void deleteValueDouble(HeadDouble& list, const string& value) {
    if (checkFillListDouble(list)) {
        cout << "Список пустой" << endl;
        return;
    }

    doubleList* current = list.head;
    while (current != nullptr && current->student != value) {
        current = current->next;
    }

    if (current == nullptr) {
        cout << value << " не найден в списке" << endl;
        return;
    }

    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        list.head = current->next;
    }

    if (current->next != nullptr) {
        current->next->prev = current->prev;
    } else {
        list.tail = current->prev;
    }

    delete current;
    list.size-=1;
}

void searchValueDouble(HeadDouble& list, const string& value) {
    if (checkFillListDouble(list)) {
        cout << "Список пустой" << endl;
        return;
    }

    doubleList* current = list.head;
    int index = 0;
    while (current != nullptr) {
        if (current->student == value) {
            cout << "Студент " << value << " найден, его индекс = " << index << endl;
            return;
        }
        index++;
        current = current->next;
    }
    cout << "Студент " << value << " не найден" << endl;
}

void printDouble(HeadDouble& list) {
    if (list.head == nullptr) {
        cout << "Список пустой" << endl;
        return;
    }

    doubleList* current = list.head;
    while (current != nullptr) {
        cout << current->student;
        if (current->next != nullptr) {
            cout << " <-> ";
        }
        current = current->next;
    }
}
