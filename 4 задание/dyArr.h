#ifndef ARRAY_H
#define ARRAY_H

#include <string>
#include <iostream>

struct Array {
    std::string* data;
    int capacity;
    int length;
};

Array* createArray(int initialCapacity = 10);
void destroyArray(Array* arr);
void addToEnd(Array* arr, const std::string& value);
void addAtIndex(Array* arr, int index, const std::string& value);
std::string getElement(const Array* arr, int index);
void removeAtIndex(Array* arr, int index);
void replaceAtIndex(Array* arr, int index, const std::string& value);
int getLength(const Array* arr);
void printArray(const Array* arr);

#endif