#ifndef LABA1_SYMPLLIST_H
#define LABA1_SYMPLLIST_H
#include <string>
#include <iostream>

struct simplyList {
    std::string key;
    std::string value;
    simplyList* next;
};

struct HeadSimply {
    simplyList* head;
    simplyList* tail;
};


HeadSimply* createFirstList();
void destroySimply(HeadSimply* list);
simplyList* createNode(const std::string& key, const std::string& value, simplyList* next = nullptr);
void addHead(HeadSimply& list, const std::string& key, const std::string& value);
void print(HeadSimply& list);
bool deleteByKey(HeadSimply& list, const std::string& key);
std::string searchByKey(HeadSimply& list, const std::string& key);

#endif //LABA1_SYMPLLIST_H