#include "bigint.h"
#include <string.h>

void bigint_init(BigInt* a) {
    memset(a->words, 0, sizeof(a->words));
}

void bigint_from_bytes(BigInt* a, const uint8_t* bytes, size_t len) {
    bigint_init(a);
    size_t words_to_copy = len / 8;
    if (words_to_copy > BIGINT_WORDS) words_to_copy = BIGINT_WORDS;
    
    for (size_t i = 0; i < words_to_copy; ++i) {
        uint64_t word = 0;
        for (int j = 0; j < 8; ++j) {
            word |= ((uint64_t)bytes[len - 1 - (i * 8 + j)]) << (j * 8);
        }
        a->words[i] = word;
    }
}

void bigint_to_bytes(const BigInt* a, uint8_t* bytes, size_t len) {
    memset(bytes, 0, len);
    size_t words_to_copy = len / 8;
    if (words_to_copy > BIGINT_WORDS) words_to_copy = BIGINT_WORDS;

    for (size_t i = 0; i < words_to_copy; ++i) {
        uint64_t word = a->words[i];
        for (int j = 0; j < 8; ++j) {
            bytes[len - 1 - (i * 8 + j)] = (uint8_t)(word >> (j * 8));
        }
    }
}

int bigint_compare(const BigInt* a, const BigInt* b) {
    for (int i = BIGINT_WORDS - 1; i >= 0; --i) {
        if (a->words[i] > b->words[i]) return 1;
        if (a->words[i] < b->words[i]) return -1;
    }
    return 0;
}

bool bigint_is_zero(const BigInt* a) {
    for (int i = 0; i < BIGINT_WORDS; ++i) {
        if (a->words[i] != 0) return false;
    }
    return true;
}

// Helper to shift left by 1 bit
static void bigint_shl(BigInt* a) {
    uint64_t carry = 0;
    for (int i = 0; i < BIGINT_WORDS; ++i) {
        uint64_t next_carry = (a->words[i] >> 63) & 1;
        a->words[i] = (a->words[i] << 1) | carry;
        carry = next_carry;
    }
}

// Basic subtraction
void bigint_sub(BigInt* res, const BigInt* a, const BigInt* b) {
    uint64_t borrow = 0;
    for (int i = 0; i < BIGINT_WORDS; ++i) {
        uint64_t val_a = a->words[i];
        uint64_t val_b = b->words[i] + borrow;
        
        // Handle borrow overflow if b->words[i] was already 2^64-1
        if (val_b < b->words[i] || val_a < val_b) {
            res->words[i] = val_a - val_b;
            borrow = 1;
        } else {
            res->words[i] = val_a - val_b;
            borrow = 0;
        }
    }
}

// Addition with modular reduction
void bigint_add_mod(BigInt* res, const BigInt* a, const BigInt* b, const BigInt* mod) {
    uint64_t carry = 0;
    for (int i = 0; i < BIGINT_WORDS; ++i) {
        uint64_t sum = a->words[i] + b->words[i] + carry;
        if (sum < a->words[i] || (sum == a->words[i] && carry > 0)) {
            carry = 1;
        } else {
            carry = 0;
        }
        res->words[i] = sum;
    }
    // If we have a carry or res >= mod, subtract mod
    if (carry || bigint_compare(res, mod) >= 0) {
        BigInt temp = *res;
        bigint_sub(res, &temp, mod);
    }
}

// Modular multiplication using double-and-add (slow but correct)
void bigint_mul_mod(BigInt* res, const BigInt* a, const BigInt* b, const BigInt* mod) {
    BigInt r;
    bigint_init(&r);
    
    for (int i = BIGINT_WORDS * 64 - 1; i >= 0; --i) {
        // r = (r * 2) % mod
        BigInt temp = r;
        bigint_add_mod(&r, &temp, &temp, mod);
        
        int word_idx = i / 64;
        int bit_idx = i % 64;
        if ((b->words[word_idx] >> bit_idx) & 1) {
            // r = (r + a) % mod
            temp = r;
            bigint_add_mod(&r, &temp, a, mod);
        }
    }
    *res = r;
}

void bigint_mod_exp(BigInt* res, const BigInt* base, const BigInt* exp, const BigInt* mod) {
    BigInt r;
    bigint_init(&r);
    r.words[0] = 1; // R = 1

    BigInt b = *base;
    
    // Find the highest set bit in exp to avoid unnecessary iterations
    int highest_bit = 0;
    for (int i = BIGINT_WORDS * 64 - 1; i >= 0; --i) {
        if ((exp->words[i / 64] >> (i % 64)) & 1) {
            highest_bit = i;
            break;
        }
    }

    for (int i = 0; i <= highest_bit; ++i) {
        if ((exp->words[i / 64] >> (i % 64)) & 1) {
            BigInt temp = r;
            bigint_mul_mod(&r, &temp, &b, mod);
        }
        BigInt temp_b = b;
        bigint_mul_mod(&b, &temp_b, &temp_b, mod);
    }
    *res = r;
}
