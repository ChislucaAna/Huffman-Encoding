#include "decode.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include "defines.h"
#include "header.h"
#include "huffman.h"
#include "io.h"
#include "node.h"

namespace {

struct DecoderOptions {
    bool show_help   = false;
    bool print_stats = false;
    std::string input_path;
    std::string output_path;
};

struct ParseResult {
    DecoderOptions options;
    std::optional<std::string> error;
};

void print_help(std::ostream &out, const char *program_name) {
    out << "Usage: " << program_name << " [-h] [-s] -i infile -o outfile\n"
        << "  -h           Show this help message and exit.\n"
        << "  -i infile    Path to the compressed file to decode.\n"
        << "  -o outfile   Path to write the decompressed output.\n"
        << "  -s           Print decompression statistics.\n";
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

int decode_main(int argc, char *argv[]) {
    const ParseResult parsed       = parse_arguments(argc, argv);
    const char       *program_name = argc > 0 ? argv[0] : "decode";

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
    // Step 1: Open input file and read header
    // -----------------------------------------------------------------------
    std::ifstream input(parsed.options.input_path, std::ios::binary);
    if (!input) {
        std::cerr << "Error: could not open input file: "
                  << parsed.options.input_path << '\n';
        return 1;
    }

    uint32_t signature = 0;
    uint16_t tree_size = 0;
    uint64_t file_size = 0;

    input.read(reinterpret_cast<char *>(&signature), sizeof(signature));
    input.read(reinterpret_cast<char *>(&tree_size),  sizeof(tree_size));
    input.read(reinterpret_cast<char *>(&file_size),  sizeof(file_size));

    if (!input) {
        std::cerr << "Error: input file is too short to contain a valid header.\n";
        return 1;
    }

    if (signature != MAGIC) {
        std::cerr << "Error: invalid compressed file (bad magic number).\n";
        return 1;
    }

    // -----------------------------------------------------------------------
    // Step 2: Read the tree dump and reconstruct the Huffman tree
    // -----------------------------------------------------------------------
    std::vector<uint8_t> tree_dump(tree_size);
    input.read(reinterpret_cast<char *>(tree_dump.data()), tree_size);
    if (static_cast<uint16_t>(input.gcount()) < tree_size) {
        std::cerr << "Error: input file truncated (tree dump incomplete).\n";
        return 1;
    }

    Node *root = HuffmanTree::rebuild_tree(tree_dump.data(), tree_size);
    if (root == nullptr) {
        std::cerr << "Error: failed to reconstruct Huffman tree.\n";
        return 1;
    }

    // -----------------------------------------------------------------------
    // Step 3: Open output file
    // -----------------------------------------------------------------------
    std::ofstream output(parsed.options.output_path, std::ios::binary);
    if (!output) {
        std::cerr << "Error: could not open output file: "
                  << parsed.options.output_path << '\n';
        node_delete(root);
        return 1;
    }

    // -----------------------------------------------------------------------
    // Step 4: Decode bits → symbols using the reconstructed tree
    // -----------------------------------------------------------------------
    {
        BitReader reader(input);
        Node     *current = root;
        uint64_t  decoded = 0;

        while (decoded < file_size) {
            uint8_t bit;
            if (!reader.read_bit(bit)) break;

            current = (bit == 0) ? current->left : current->right;

            if (current->is_leaf()) {
                output.write(reinterpret_cast<const char *>(&current->symbol), 1);
                ++decoded;
                current = root;
            }
        }

        if (parsed.options.print_stats) {
            const uint64_t header_bytes   = sizeof(uint32_t) + sizeof(uint16_t) + sizeof(uint64_t);
            const uint64_t compressed_size =
                header_bytes + tree_size + reader.bytes_read();

            const double saving =
                file_size > 0
                    ? 100.0 * (1.0 - static_cast<double>(compressed_size) /
                                         static_cast<double>(file_size))
                    : 0.0;

            std::cerr << "Compressed file size   : " << compressed_size << " bytes\n"
                      << "Decompressed file size : " << file_size       << " bytes\n"
                      << "Space saving           : " << std::fixed
                      << std::setprecision(2) << saving                 << "%\n";
        }
    }

    // -----------------------------------------------------------------------
    // Step 5: Clean up
    // -----------------------------------------------------------------------
    node_delete(root);
    return 0;
}
