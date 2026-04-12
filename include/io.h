#ifndef HUFFMANENCODING_IO_H
#define HUFFMANENCODING_IO_H

#include "code.h"
#include "defines.h"
#include <cstdint>
#include <fstream>

// Buffered bit-writer: accumulates bits into a BLOCK-sized byte buffer
// and flushes whole bytes to the underlying output stream.
class BitWriter {
public:
    explicit BitWriter(std::ofstream &out);
    ~BitWriter();

    // Write all bits of code to the output stream.
    void write_code(const Code &code);

    // Flush any buffered bits (zero-padding the final byte if needed).
    void flush();

    // Total bytes written to the stream so far.
    uint64_t bytes_written() const;

private:
    std::ofstream &out;
    uint8_t buf[BLOCK];
    uint32_t bit_index;   // next bit position to fill inside buf
    uint64_t total_bytes;

    void flush_full_block();
};

// Buffered bit-reader: reads a BLOCK-sized byte buffer at a time
// and serves individual bits on demand.
class BitReader {
public:
    explicit BitReader(std::ifstream &in);

    // Read the next bit into out_bit. Returns false on EOF.
    bool read_bit(uint8_t &out_bit);

    // Total bytes consumed from the stream so far.
    uint64_t bytes_read() const;

private:
    std::ifstream &in;
    uint8_t buf[BLOCK];
    uint32_t bit_index;      // next bit position to read inside buf
    uint32_t bits_available; // valid bits in the current buffer fill
    uint64_t total_bytes;

    bool fill_buffer();
};

#endif //HUFFMANENCODING_IO_H
