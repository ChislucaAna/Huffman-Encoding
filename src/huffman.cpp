#include "huffman.h"
#include "pq.h"
#include "stack.h"

// ---------------------------------------------------------------------------
// build_tree
// ---------------------------------------------------------------------------
Node *HuffmanTree::build_tree(const uint64_t histogram[ALPHABET]) {
    PriorityQueue pq;

    for (uint32_t i = 0; i < ALPHABET; ++i) {
        if (histogram[i] > 0) {
            pq.enqueue(new Node(static_cast<uint8_t>(i), histogram[i]));
        }
    }

    while (pq.size() >= 2) {
        Node *left  = pq.dequeue();
        Node *right = pq.dequeue();
        pq.enqueue(node_join(left, right));
    }

    return pq.dequeue();
}

// ---------------------------------------------------------------------------
// build_codes (recursive helper + public entry point)
// ---------------------------------------------------------------------------
void HuffmanTree::build_codes_helper(Node *node, Code &current,
                                     Code table[ALPHABET]) {
    if (node == nullptr) return;

    if (node->is_leaf()) {
        table[node->symbol] = current;
        return;
    }

    // Traverse left: push 0, recurse, pop
    current.push_bit(0);
    build_codes_helper(node->left, current, table);
    uint8_t discarded;
    current.pop_bit(discarded);

    // Traverse right: push 1, recurse, pop
    current.push_bit(1);
    build_codes_helper(node->right, current, table);
    current.pop_bit(discarded);
}

void HuffmanTree::build_codes(Node *root, Code table[ALPHABET]) {
    Code current;
    build_codes_helper(root, current, table);
}

// ---------------------------------------------------------------------------
// dump_tree  (post-order: left → right → node)
// ---------------------------------------------------------------------------
void HuffmanTree::dump_tree(Node *root, std::ofstream &out) {
    if (root == nullptr) return;

    dump_tree(root->left,  out);
    dump_tree(root->right, out);

    if (root->is_leaf()) {
        uint8_t marker = 'L';
        out.write(reinterpret_cast<const char *>(&marker), 1);
        out.write(reinterpret_cast<const char *>(&root->symbol), 1);
    } else {
        uint8_t marker = 'I';
        out.write(reinterpret_cast<const char *>(&marker), 1);
    }
}

// ---------------------------------------------------------------------------
// rebuild_tree  (reconstruct from post-order dump using a node stack)
// ---------------------------------------------------------------------------
Node *HuffmanTree::rebuild_tree(const uint8_t *tree_dump, uint16_t tree_size) {
    Stack stack;

    for (uint16_t i = 0; i < tree_size; ++i) {
        if (tree_dump[i] == 'L') {
            ++i;
            Node *leaf = new Node(tree_dump[i], 0);
            stack.push(leaf);
        } else if (tree_dump[i] == 'I') {
            Node *right = stack.pop();
            Node *left  = stack.pop();
            stack.push(node_join(left, right));
        }
    }

    return stack.pop();
}
