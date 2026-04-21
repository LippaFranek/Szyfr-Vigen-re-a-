#include <iostream>
#include <string>

#include "functions.h"

int main(int argc, char **argv) {
    bool encr = 0, decr = 0, break_code = 0;
    std::string infile_name{}, outfile_name{}, keyfile_name{};
    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            std::string arg = argv[i];
            if (arg == "--en") {
                encr = true;
                std::cout << "Encoding true\n";
            } else if (arg == "--de") {
                decr = true;
                std::cout << "Decoding true\n";
            } else if (arg == "--br") {
                break_code = true;
                std::cout << "Breaking code true\n";
            } else if (arg == "-i") {
                i += 1;
                infile_name = argv[i];
                std::cout << "Input file name: " << infile_name << std::endl;
            } else if (arg == "-o") {
                i += 1;
                outfile_name = argv[i];
                std::cout << "Output file name: " << outfile_name << std::endl;
            } else if (arg == "-k") {
                i += 1;
                keyfile_name = argv[i];
                std::cout << "Key file name: " << keyfile_name << std::endl;
            } else {
                std::cout << arg << " is not a viable argument\n";
                std::cout << "Available arguments:\n--en\n--de\n--br\n-i "
                             "<file_name>\n-o <file_name>\n-k <file_name>\n";
                return 1;
            }
        }
    } else {
        std::cout << "No arguments provided.\n";
        std::cout << "Available arguments:\n--en\n--de\n--br\n-i "
                     "<file_name>\n-o <file_name>\n-k <file_name>\n";
        return 1;
    }
    if (encr && decr) {
        std::cout << "You can't encode and decode at the same time\n";
        return 1;
    }
    if (encr && break_code) {
        std::cout << "You can't encode and break code at the same time\n";
        return 1;
    }
    if (decr && break_code) {
        std::cout << "You can't decode and break code at the same time\n";
        return 1;
    }
    if (infile_name.empty()) {
        std::cout << "No input file given\nWrite the input file name "
                     "after -i flag\n";
        return 1;
    }
    if (outfile_name.empty()) {
        std::cout << "No output file given\nWrite the output file name "
                     "after -o flag\n";
        return 1;
    }
    if (encr) {
        if (keyfile_name.empty()) {
            std::cout << "No key file given\nWrite the key file "
                         "name after -k flag\n";
            return 1;
        }
        std::cout << "Encoding...\n";
        encode(infile_name, outfile_name, keyfile_name);
        return 0;
    }
    if (decr) {
        if (keyfile_name.empty()) {
            std::cout << "No key file given\nWrite the key file "
                         "name after -k flag\n";
            return 1;
        }
        std::cout << "Decrypting...\n";
        decode_with_key(infile_name, outfile_name, keyfile_name);
        return 0;
    }
    if (break_code) {
        std::cout << "Breaking code...\n";
        decode_without_key(infile_name, outfile_name, keyfile_name);
        return 0;
    }
    return 0;
}