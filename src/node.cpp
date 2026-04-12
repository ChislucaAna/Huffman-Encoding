#include "node.h"

Node::Node(uint8_t symbol, uint64_t frequency)
    : left(nullptr), right(nullptr), symbol(symbol), frequency(frequency) {}

bool Node::is_leaf() const {
    return left == nullptr && right == nullptr;
}

Node *node_join(Node *left, Node *right) {
    Node *parent = new Node('$', left->frequency + right->frequency);
    parent->left = left;
    parent->right = right;
    return parent;
}

void node_delete(Node *root) {
    if (root == nullptr) return;
    node_delete(root->left);
    node_delete(root->right);
    delete root;
}
