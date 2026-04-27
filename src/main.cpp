#include <iostream>
#include <filesystem>
#include <string>
#include <vector>
#include "encryptor.hpp"

namespace fs = std::filesystem;

void print_usage(const char* prog_name) {
    std::cout << "Usage: " << prog_name << " [options]\n"
              << "Options:\n"
              << "  --target <path>    Directory to process (default: current directory)\n"
              << "  --dry-run          Simulate encryption without modifying files\n"
              << "  --secure-wipe      Securely zero out keys in memory after use\n"
              << "  --verbose          Show detailed cryptographic information\n"
              << "  --help             Show this help message\n";
}

int main(int argc, char* argv[]) {
    std::cout << "NullPoint Educational Cryptographic Utility" << std::endl;

    fs::path target_path = fs::current_path();
    bool dry_run = false;
    bool secure_wipe = false;
    bool verbose = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--target" && i + 1 < argc) {
            target_path = argv[++i];
        } else if (arg == "--dry-run") {
            dry_run = true;
        } else if (arg == "--secure-wipe") {
            secure_wipe = true;
        } else if (arg == "--verbose") {
            verbose = true;
        } else if (arg == "--help") {
            print_usage(argv[0]);
            return 0;
        } else {
            std::cerr << "Unknown option: " << arg << std::endl;
            print_usage(argv[0]);
            return 1;
        }
    }

    if (!fs::exists(target_path) || !fs::is_directory(target_path)) {
        std::cerr << "Error: Target path is not a directory: " << target_path << std::endl;
        return 1;
    }

    std::cout << "Target Directory: " << target_path << std::endl;
    if (dry_run) std::cout << "[DRY RUN] No files will be modified." << std::endl;
    if (verbose) std::cout << "[VERBOSE] Detailed cryptographic info enabled." << std::endl;

    try {
        Encryptor encryptor(dry_run, secure_wipe, verbose);
        encryptor.process_directory(target_path);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
