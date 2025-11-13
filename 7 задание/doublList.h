#ifndef LABA1_DOUBLLIST_H
#define LABA1_DOUBLLIST_H
#include <iostream>
#include <string>

struct doubleList {
    std::string student;
    doubleList* next;
    doubleList* prev;
};

struct HeadDouble {
    doubleList* head;
    doubleList* tail;
    int size;
};


doubleList* createNodeDouble(const std::string& value, doubleList* next, doubleList* prev);
void destroyDouble(HeadDouble* list);
HeadDouble* createFirstListDouble();
bool checkFillListDouble(HeadDouble& list);
void addHeadDouble(HeadDouble& list, const std::string& value);
void addBackDouble(HeadDouble& list, const std::string& value);
void addAfterIndexDouble(HeadDouble& list, int index, const std::string& value);
void addBeforeIndexDouble(HeadDouble& list, int index, const std::string& value);
void deleteHeadDouble(HeadDouble& list);
void deleteTailDouble(HeadDouble& list);
void deleteAfterIndexDouble(HeadDouble& list, int index);
void deleteBeforeIndexDouble(HeadDouble& list, int index);
void deleteValueDouble(HeadDouble& list, const std::string& value);
void searchValueDouble(HeadDouble& list, const std::string& value);
void printDouble(HeadDouble& list);

#endif //LABA1_DOUBLLIST_H