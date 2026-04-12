#include "stack.h"

Stack::Stack() : top(0) {}

bool Stack::push(Node *node) {
    if (top >= MAX_SIZE) return false;
    items[top++] = node;
    return true;
}

Node *Stack::pop() {
    if (top == 0) return nullptr;
    return items[--top];
}

bool Stack::empty() const { return top == 0; }

uint32_t Stack::size() const { return top; }
