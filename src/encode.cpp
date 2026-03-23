#include "encode.h"

#include <fstream>
#include <iostream>
#include <optional>
#include <string>

//A class is used class when modeling a project component with state + behavior
//An anonymous namespace is used when hiding helper functions/types that should stay inside one .cpp file
//the contents exist only inside the translation unit generated from encode.cpp(at compile time)
//so it cannot be accesed by any other cpp file which is perfect cause we dont need that
namespace {

// This struct stores everything we learn from the command line.
// Keeping the settings together makes the program easier to manage.
struct EncoderOptions {
    bool show_help = false;
    bool print_stats = false;
    std::string input_path;
    std::string output_path;
};

// The parser returns both:
// 1. the options it found
// 2. an error message if something was wrong
struct ParseResult {
    EncoderOptions options;
    std::optional<std::string> error;
};

void print_help(std::ostream &out, const char *program_name) {
    out << "Usage: " << program_name << " [-h] [-s] -i infile -o outfile\n"
        << "  -h           Show this help message and exit.\n"
        << "  -i infile    Path to the input file to encode.\n"
        << "  -o outfile   Path to write the encoded output.\n"
        << "  -s           Print compression statistics.\n";
}

ParseResult parse_arguments(int argc, char *argv[]) {
    /*
     argc=argument_count=how many arguments were given by user at runtime
     argv=the actual command-line pieces(arguments) given by the user
     char* argv[]=array of char* = each element is a null terminated char sequence
    */
    ParseResult result;

    // Start at 1 because argv[0] is the program name.
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];

        if (arg == "-h") {
            result.options.show_help = true;
        } else if (arg == "-s") {
            result.options.print_stats = true;
        } else if (arg == "-i") {
            // -i must be followed by a file name.
            if (i + 1 >= argc) {
                result.error = "missing filename after -i";
                return result;
            }
            result.options.input_path = argv[++i];
        } else if (arg == "-o") {
            // -o must also be followed by a file name.
            if (i + 1 >= argc) {
                result.error = "missing filename after -o";
                return result;
            }
            result.options.output_path = argv[++i];
        } else {
            // Any flag we do not recognize is an error.
            result.error = "unsupported argument: " + arg;
            return result;
        }
    }

    // If the user only wants help, we do not require input/output files.
    if (!result.options.show_help) {
        if (result.options.input_path.empty()) {
            result.error = "missing required -i infile";
        } else if (result.options.output_path.empty()) {
            result.error = "missing required -o outfile";
        }
    }

    return result;
}

} // namespace

int encode_main(int argc, char *argv[]) {
    const ParseResult parsed = parse_arguments(argc, argv);
    const char *program_name = argc > 0 ? argv[0] : "encode";

    // If parsing failed, show the error and the correct usage.
    if (parsed.error.has_value()) {
        std::cerr << "Error: " << *parsed.error << '\n';
        print_help(std::cerr, program_name);
        return 1;
    }

    // If the user asked for help, print it and exit normally.
    if (parsed.options.show_help) {
        print_help(std::cout, program_name);
        return 0;
    }

    // First milestone: just make sure the input file can be opened.
    std::ifstream input(parsed.options.input_path, std::ios::binary);
    if (!input) {
        std::cerr << "Error: could not open input file: "
                  << parsed.options.input_path << '\n';
        return 1;
    }

    // First milestone: just make sure the output file can be opened.
    std::ofstream output(parsed.options.output_path, std::ios::binary);
    if (!output) {
        std::cerr << "Error: could not open output file: "
                  << parsed.options.output_path << '\n';
        return 1;
    }

    // We accept -s now, even though the real statistics are not added yet. TO DO
    if (parsed.options.print_stats) {
        std::cout << "Statistics reporting is not implemented yet.\n";
    }

    // Later, this is where the real Huffman encoding function will be called. TO DO
    std::cout << "Argument parsing and file opening succeeded.\n";
    return 0;
}
