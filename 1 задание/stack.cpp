#include"stack.h"

using namespace std;

void push(Stack*& top, const string& task) {
    Stack* new_node = new Stack;
    new_node->task = task;
    new_node->next = top;
    top = new_node;
}

string pop(Stack*& top) {
    if (top == nullptr) {
        return "";
    }
    Stack* temp = top;
    string task = top->task;
    top = top->next;
    delete temp;
    return task;
}

bool isEmpty(Stack* top) {
    return top == nullptr;
}
