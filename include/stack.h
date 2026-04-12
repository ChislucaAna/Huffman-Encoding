#ifndef HUFFMANENCODING_STACK_H
#define HUFFMANENCODING_STACK_H

#include "node.h"
#include <cstdint>

// Stack of Node pointers used to reconstruct the Huffman tree during decoding.
class Stack {
public:
    Stack();

    bool push(Node *node);
    Node *pop();
    bool empty() const;
    uint32_t size() const;

private:
    static constexpr uint32_t MAX_SIZE = 512;
    Node *items[MAX_SIZE];
    uint32_t top;
};

#endif //HUFFMANENCODING_STACK_H
