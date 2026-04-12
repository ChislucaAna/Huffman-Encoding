#ifndef HUFFMANENCODING_NODE_H
#define HUFFMANENCODING_NODE_H

#include <cstdint>

class Node {
public:
    Node *left;
    Node *right;
    uint8_t symbol;
    uint64_t frequency;

    Node(uint8_t symbol, uint64_t frequency);

    bool is_leaf() const;
};

Node *node_join(Node *left, Node *right);
void node_delete(Node *root);

#endif //HUFFMANENCODING_NODE_H
