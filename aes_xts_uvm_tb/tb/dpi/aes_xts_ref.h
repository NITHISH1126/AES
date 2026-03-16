// #ifndef AES_XTS_REF_H
// #define AES_XTS_REF_H

// #include <stdint.h>

// #define AES_XTS_ENCRYPT 1
// #define AES_XTS_DECRYPT 2

// typedef struct
// {
//     int mode;           // encrypt or decrypt
//     int data_bytes;     // total input size

//     uint8_t key1[16];   // AES data key
//     uint8_t key2[16];   // AES tweak key
//     uint8_t sector[16]; // sector / IV

// } aes_xts_cfg_t;

// void aes_xts_model(
//         aes_xts_cfg_t *cfg,
//         uint8_t *input,
//         uint8_t *output);

// #endif

#ifndef AES_XTS_REF_H
#define AES_XTS_REF_H

#include <stdint.h>

#define AES_BLOCK 16

typedef struct
{
    uint8_t key1[32];
    uint8_t key2[32];
    uint8_t sector[16];
    int key_bytes;
    int data_bytes;
    int encrypt;   // 1 = encrypt , 0 = decrypt

} aes_xts_cfg_t;

void aes_xts_model(
        aes_xts_cfg_t *cfg,
        uint8_t *input,
        uint8_t *output);

#endif