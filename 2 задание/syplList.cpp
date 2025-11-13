#include "symplList.h"
#include <iostream>

using namespace std;

simplyList* createNode(const string& key, const string& value, simplyList* next) {
    simplyList* newNode = new simplyList;
    newNode->key = key;
    newNode->value = value;
    newNode->next = next;
    return newNode;
}

HeadSimply* createFirstList() {
    HeadSimply* newList = new HeadSimply;
    newList->head = nullptr;
    newList->tail = nullptr;
    return newList;
}

void destroySimply(HeadSimply* list) {
    if (!list) return;

    simplyList* current = list->head;
    while (current != nullptr) {
        simplyList* next = current->next;
        delete current;
        current = next;
    }
    delete list;
}

void addHead(HeadSimply& list, const string& key, const string& value) {
    simplyList* newHead = createNode(key, value, list.head);
    list.head = newHead;
    if (list.tail == nullptr) {
        list.tail = newHead;
    }
}

string searchByKey(HeadSimply& list, const string& key) {
    simplyList* current = list.head;
    while (current != nullptr) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    return "";
}

void print(HeadSimply& list) {
    simplyList* current = list.head;
    int index = 0;
    while (current != nullptr) {
        cout << "[" << current->key << " : " << current->value << " ]";
        cout << " -> ";
        current = current->next;
        index++;
    }
    cout << "[NULL]" << endl;
}

bool deleteByKey(HeadSimply& list, const string& key) {
    if (list.head->key == key) {
        simplyList* temp = list.head;
        list.head = list.head->next;
        if (list.head == nullptr) {
            list.tail = nullptr;
        }
        delete temp;
        return true;
    }

    simplyList* current = list.head;
    while (current->next != nullptr && current->next->key != key) {
        current = current->next;
    }

    if (current->next == nullptr) {
        return false;
    }

    simplyList* temp = current->next;
    current->next = temp->next;

    if (temp == list.tail) {
        list.tail = current;
    }

    delete temp;
    return true;
}