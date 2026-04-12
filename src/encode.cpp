#include "encode.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <optional>
#include <string>

#include "code.h"
#include "defines.h"
#include "header.h"
#include "huffman.h"
#include "io.h"
#include "node.h"

namespace {

struct EncoderOptions {
    bool show_help   = false;
    bool print_stats = false;
    std::string input_path;
    std::string output_path;
};

struct ParseResult {
    EncoderOptions options;
    std::optional<std::string> error;
};

void print_help(std::ostream &out, const char *program_name) {
    out << "Usage: " << program_name << " [-h] [-s] -i infile -o outfile\n"
        << "  -h           Show this help message and exit.\n"
        << "  -i infile    Path to the input file to encode.\n"
        << "  -o outfile   Path to write the compressed output.\n"
        << "  -s           Print compression statistics.\n";
}

ParseResult parse_arguments(int argc, char *argv[]) {
    ParseResult result;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "-h") {
            result.options.show_help = true;
        } else if (arg == "-s") {
            result.options.print_stats = true;
        } else if (arg == "-i") {
            if (i + 1 >= argc) { result.error = "missing filename after -i"; return result; }
            result.options.input_path = argv[++i];
        } else if (arg == "-o") {
            if (i + 1 >= argc) { result.error = "missing filename after -o"; return result; }
            result.options.output_path = argv[++i];
        } else {
            result.error = "unsupported argument: " + arg;
            return result;
        }
    }

    if (!result.options.show_help) {
        if (result.options.input_path.empty())
            result.error = "missing required -i infile";
        else if (result.options.output_path.empty())
            result.error = "missing required -o outfile";
    }

    return result;
}

} // namespace

int encode_main(int argc, char *argv[]) {
    const ParseResult parsed       = parse_arguments(argc, argv);
    const char       *program_name = argc > 0 ? argv[0] : "encode";

    if (parsed.error.has_value()) {
        std::cerr << "Error: " << *parsed.error << '\n';
        print_help(std::cerr, program_name);
        return 1;
    }

    if (parsed.options.show_help) {
        print_help(std::cout, program_name);
        return 0;
    }

    // -----------------------------------------------------------------------
    // Step 1: Open input file and build histogram
    // -----------------------------------------------------------------------
    std::ifstream input(parsed.options.input_path, std::ios::binary);
    if (!input) {
        std::cerr << "Error: could not open input file: "
                  << parsed.options.input_path << '\n';
        return 1;
    }

    uint64_t histogram[ALPHABET] = {};

    {
        uint8_t byte;
        while (input.read(reinterpret_cast<char *>(&byte), 1)) {
            ++histogram[byte];
        }
    }

    // -----------------------------------------------------------------------
    // Step 2: Force at least two distinct symbols (indices 0 and 255)
    // -----------------------------------------------------------------------
    ++histogram[0];
    ++histogram[255];

    // -----------------------------------------------------------------------
    // Step 3: Build Huffman tree
    // -----------------------------------------------------------------------
    Node *root = HuffmanTree::build_tree(histogram);

    // -----------------------------------------------------------------------
    // Step 4: Build code table
    // -----------------------------------------------------------------------
    Code table[ALPHABET];
    HuffmanTree::build_codes(root, table);

    // -----------------------------------------------------------------------
    // Step 5: Count unique symbols → compute tree_size
    // -----------------------------------------------------------------------
    uint32_t unique_symbols = 0;
    for (uint32_t i = 0; i < ALPHABET; ++i) {
        if (histogram[i] > 0) ++unique_symbols;
    }
    const uint16_t tree_size = static_cast<uint16_t>(3 * unique_symbols - 1);

    // -----------------------------------------------------------------------
    // Step 5b: Get original file size
    // -----------------------------------------------------------------------
    const uint64_t file_size =
        static_cast<uint64_t>(std::filesystem::file_size(parsed.options.input_path));

    // -----------------------------------------------------------------------
    // Step 6: Open output file
    // -----------------------------------------------------------------------
    std::ofstream output(parsed.options.output_path, std::ios::binary);
    if (!output) {
        std::cerr << "Error: could not open output file: "
                  << parsed.options.output_path << '\n';
        node_delete(root);
        return 1;
    }

    // -----------------------------------------------------------------------
    // Step 7: Write header  (fields individually to avoid struct padding)
    // -----------------------------------------------------------------------
    const uint32_t magic = MAGIC;
    output.write(reinterpret_cast<const char *>(&magic),     sizeof(magic));
    output.write(reinterpret_cast<const char *>(&tree_size), sizeof(tree_size));
    output.write(reinterpret_cast<const char *>(&file_size), sizeof(file_size));

    const uint64_t header_bytes = sizeof(magic) + sizeof(tree_size) + sizeof(file_size);

    // -----------------------------------------------------------------------
    // Step 8: Write post-order tree dump
    // -----------------------------------------------------------------------
    HuffmanTree::dump_tree(root, output);

    // -----------------------------------------------------------------------
    // Step 9: Re-read input, write Huffman codes bit by bit
    // -----------------------------------------------------------------------
    input.clear();
    input.seekg(0, std::ios::beg);

    {
        BitWriter writer(output);
        uint8_t byte;
        while (input.read(reinterpret_cast<char *>(&byte), 1)) {
            writer.write_code(table[byte]);
        }
        // flush() is called in BitWriter's destructor, but we also need the
        // bytes_written value, so flush explicitly before the destructor runs.
        writer.flush();

        if (parsed.options.print_stats) {
            const uint64_t compressed_size =
                header_bytes + tree_size + writer.bytes_written();
            const double saving =
                file_size > 0
                    ? 100.0 * (1.0 - static_cast<double>(compressed_size) /
                                         static_cast<double>(file_size))
                    : 0.0;

            std::cout << "Uncompressed file size : " << file_size        << " bytes\n"
                      << "Compressed file size   : " << compressed_size  << " bytes\n"
                      << "Space saving           : " << std::fixed
                      << std::setprecision(2) << saving                  << "%\n";
        }
    }

    // -----------------------------------------------------------------------
    // Step 10: Clean up
    // -----------------------------------------------------------------------
    node_delete(root);
    return 0;
}
