#ifndef CRYPTO_H
#define CRYPTO_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t round_keys[240]; // 15 round keys * 16 bytes for AES-256
} AES256Context;

int aes_ni_supported(void);
void aes256_encrypt_block_ni(const uint8_t* round_keys, const uint8_t* plaintext, uint8_t* ciphertext);

void aes256_init_key(AES256Context* ctx, const uint8_t* key);
void aes_256_gcm_encrypt(const AES256Context* ctx, const uint8_t* iv, const uint8_t* plaintext, size_t len, uint8_t* ciphertext, uint8_t* tag);
void rsa_4096_encrypt(const uint8_t* public_key, const uint8_t* data, size_t len, uint8_t* encrypted_data);
void secure_wipe_memory(void* v, size_t n);

#ifdef __cplusplus
}
#endif

#endif
