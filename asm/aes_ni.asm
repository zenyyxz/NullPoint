; AES-NI optimized functions
section .text
global aes_ni_supported
global aes256_encrypt_block_ni

aes_ni_supported:
    mov eax, 1
    cpuid
    bt ecx, 25 ; Check bit 25 of ECX for AES-NI support
    setc al
    movzx eax, al
    ret

; void aes256_encrypt_block_ni(const uint8_t* round_keys, const uint8_t* plaintext, uint8_t* ciphertext)
; rdi = round_keys, rsi = plaintext, rdx = ciphertext
aes256_encrypt_block_ni:
    movdqu xmm0, [rsi]         ; Load plaintext
    movdqu xmm1, [rdi]         ; Load initial round key
    pxor xmm0, xmm1            ; Initial XOR

    %assign i 1
    %rep 13
        movdqu xmm1, [rdi + i*16]
        aesenc xmm0, xmm1
        %assign i i+1
    %endrep

    movdqu xmm1, [rdi + 14*16] ; Final round key
    aesenclast xmm0, xmm1      ; Final round
    movdqu [rdx], xmm0         ; Store ciphertext
    ret
