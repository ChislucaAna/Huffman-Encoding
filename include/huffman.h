#ifndef HUFFMANENCODING_HUFFMAN_H
#define HUFFMANENCODING_HUFFMAN_H

#include "node.h"
#include "code.h"
#include "defines.h"
#include <cstdint>
#include <fstream>

class HuffmanTree {
public:
    // Build a Huffman tree from a frequency histogram; returns the root.
    static Node *build_tree(const uint64_t histogram[ALPHABET]);

    // Populate a code table (ALPHABET entries) given the root of a Huffman tree.
    static void build_codes(Node *root, Code table[ALPHABET]);

    // Reconstruct a Huffman tree from its post-order byte dump; returns the root.
    static Node *rebuild_tree(const uint8_t *tree_dump, uint16_t tree_size);

    // Write the post-order tree dump to out ('L'<sym> for leaves, 'I' for internal).
    static void dump_tree(Node *root, std::ofstream &out);

private:
    static void build_codes_helper(Node *node, Code &current, Code table[ALPHABET]);
};

#endif //HUFFMANENCODING_HUFFMAN_H
