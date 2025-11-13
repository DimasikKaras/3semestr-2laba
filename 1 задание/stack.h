#ifndef LABA2_STACK_H
#define LABA2_STACK_H

#include <string>

struct Stack {
    std::string task;
    Stack* next;
};

struct Top {
    Stack* top;
};

void push(Stack*& top, const std::string& task);
std::string pop(Stack*& top);
bool isEmpty(Stack* top);

#endif //LABA2_STACK_H