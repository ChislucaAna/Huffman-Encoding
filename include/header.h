#ifndef HUFFMANENCODING_HEADER_H
#define HUFFMANENCODING_HEADER_H

#include <cstdint>

// This struct is written at the start of every compressed file.
// It stores the basic information needed by the decoder.
struct Header {
    std::uint32_t signature = 0;
    std::uint16_t tree_size = 0;
    std::uint64_t file_size = 0;
};

#endif // HUFFMANENCODING_HEADER_H
