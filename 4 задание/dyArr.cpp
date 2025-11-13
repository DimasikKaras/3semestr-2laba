#include <iostream>
#include "dyArr.h"

using namespace std;

Array* createArray(int initialCapacity) {
    Array* arr = new Array;
    arr->data = new string[initialCapacity];
    arr->capacity = initialCapacity;
    arr->length = 0;
    return arr;
}

void destroyArray(Array* arr) {
    delete[] arr->data;
    delete arr;
}

void addToEnd(Array* arr, const string& value) {
    if (arr->length >= arr->capacity) {
        int newCapacity = arr->capacity * 2;
        string* newData = new string[newCapacity];
        for (int i = 0; i < arr->length; i++) {
            newData[i] = arr->data[i];
        }
        delete[] arr->data;
        arr->data = newData;
        arr->capacity = newCapacity;
    }
    arr->data[arr->length] = value;
    arr->length++;
}

void addAtIndex(Array* arr, int index, const string& value) {
    if (index < 0 || index > arr->length) {
        throw runtime_error("error");
    }
    if (arr->length >= arr->capacity) {
        int newCapacity = arr->capacity * 2;
        string* newData = new string[newCapacity];
        for (int i = 0; i < arr->length; i++) {
            newData[i] = arr->data[i];
        }
        delete[] arr->data;
        arr->data = newData;
        arr->capacity = newCapacity;
    }
    for (int i = arr->length; i > index; i--) {
        arr->data[i] = arr->data[i - 1];
    }
    arr->data[index] = value;
    arr->length++;
}

string getElement(const Array* arr, int index) {
    if (index < 0 || index >= arr->length) {
        throw runtime_error("error");
    }
    return arr->data[index];
}

void removeAtIndex(Array* arr, int index) {
    if (index < 0 || index >= arr->length) {
        throw runtime_error("error");
    }
    for (int i = index; i < arr->length - 1; i++) {
        arr->data[i] = arr->data[i + 1];
    }
    arr->length--;
}

void replaceAtIndex(Array* arr, int index, const string& value) {
    if (index < 0 || index >= arr->length) {
        throw runtime_error("error");
    }
    arr->data[index] = value;
}

int getLength(const Array* arr) {
    return arr->length;
}

void printArray(const Array* arr) {
    if (arr->length == 0) {
        cout << "error" << endl;
        return;
    }
    cout << "[";
    for (int i = 0; i < arr->length; i++) {
        cout << arr->data[i];
        if (i < arr->length - 1) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
}