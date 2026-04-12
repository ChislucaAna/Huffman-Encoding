#ifndef HUFFMANENCODING_CODE_H
#define HUFFMANENCODING_CODE_H

#include "defines.h"
#include <cstdint>

// Code represents a variable-length bit sequence (stack of bits).
// Bits are stored LSB-first inside each byte of the bits array.
class Code {
public:
    Code();

    uint32_t size() const;
    bool empty() const;
    bool full() const;

    // Push a single bit (0 or 1). Returns false if already full.
    bool push_bit(uint8_t bit);

    // Pop a single bit into out_bit. Returns false if already empty.
    bool pop_bit(uint8_t &out_bit);

    // Read bit at position index (0 = oldest/least-significant).
    uint8_t get_bit(uint32_t index) const;

    const uint8_t *get_bits() const;

private:
    uint32_t top;
    uint8_t bits[MAX_CODE_SIZE];
};

#endif //HUFFMANENCODING_CODE_H
