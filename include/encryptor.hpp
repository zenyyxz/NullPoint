#ifndef ENCRYPTOR_HPP
#define ENCRYPTOR_HPP

#include <filesystem>
#include <vector>
#include <cstdint>

struct FileHeader {
    uint8_t magic[8];       // "NULLPT1"
    uint8_t encrypted_key[512]; // RSA-4096 encrypted AES key
    uint8_t iv[12];         // 96-bit nonce
    uint8_t tag[16];        // GCM auth tag
};

class Encryptor {
public:
    Encryptor(bool dry_run = false, bool secure_wipe = false, bool verbose = false);
    void process_directory(const std::filesystem::path& path);

private:
    void encrypt_file(const std::filesystem::path& file_path);
    uint8_t public_key_n[512];
    bool dry_run;
    bool secure_wipe;
    bool verbose;
};

#endif
