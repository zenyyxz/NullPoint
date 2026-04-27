#ifndef BIGINT_H
#define BIGINT_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define BIGINT_WORDS 64 // 64 * 64 bits = 4096 bits

typedef struct {
    uint64_t words[BIGINT_WORDS];
} BigInt;

void bigint_init(BigInt* a);
void bigint_from_bytes(BigInt* a, const uint8_t* bytes, size_t len);
void bigint_to_bytes(const BigInt* a, uint8_t* bytes, size_t len);

void bigint_add(BigInt* res, const BigInt* a, const BigInt* b);
void bigint_sub(BigInt* res, const BigInt* a, const BigInt* b);
void bigint_add_mod(BigInt* res, const BigInt* a, const BigInt* b, const BigInt* mod);
void bigint_mul_mod(BigInt* res, const BigInt* a, const BigInt* b, const BigInt* mod);
void bigint_mod_exp(BigInt* res, const BigInt* base, const BigInt* exp, const BigInt* mod);

bool bigint_is_zero(const BigInt* a);
int bigint_compare(const BigInt* a, const BigInt* b);

#endif
