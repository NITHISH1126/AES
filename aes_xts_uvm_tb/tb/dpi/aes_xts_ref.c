// // #include <stdio.h>
// // #include <string.h>

// // #include "aes.h"
// // #include "aes_xts_ref.h"

// // #define BLOCK 16

// // static void print_block(const char *name, uint8_t *b)
// // {
// //     printf("%s : ", name);
// //     for(int i=0;i<16;i++)
// //         printf("%02x ", b[i]);
// //     printf("\n");
// // }

// // static void gf_mul_alpha(uint8_t *tweak)
// // {
// //     uint8_t carry = tweak[15] >> 7;

// //     for(int i=15;i>0;i--)
// //         tweak[i] = (tweak[i]<<1) | (tweak[i-1]>>7);

// //     tweak[0] <<= 1;

// //     if(carry)
// //         tweak[0] ^= 0x87;
// // }

// // void aes_xts_model(aes_xts_cfg_t *cfg,uint8_t *input,uint8_t *output)
// // {
// //     struct AES_ctx ctx_data;
// //     struct AES_ctx ctx_tweak;

// //     uint8_t tweak[16];
// //     uint8_t tmp[16];

// //     int blocks = cfg->data_bytes / BLOCK;

// //     AES_init_ctx(&ctx_data,cfg->key1);
// //     AES_init_ctx(&ctx_tweak,cfg->key2);

// //     memcpy(tweak,cfg->sector,16);

// //     AES_ECB_encrypt(&ctx_tweak,tweak);

// //     printf("\n===== AES-XTS DEBUG =====\n");

// //     for(int b=0;b<blocks;b++)
// //     {
// //         uint8_t *in  = &input[b*BLOCK];
// //         uint8_t *out = &output[b*BLOCK];

// //         printf("\nBLOCK %d\n",b);

// //         print_block("P",in);
// //         print_block("T",tweak);

// //         for(int i=0;i<16;i++)
// //             tmp[i] = in[i] ^ tweak[i];

// //         print_block("X = P^T",tmp);

// //         AES_ECB_encrypt(&ctx_data,tmp);

// //         print_block("Y = AES(X)",tmp);

// //         for(int i=0;i<16;i++)
// //             out[i] = tmp[i] ^ tweak[i];

// //         print_block("C = Y^T",out);

// //         if(b < blocks-1)
// //             gf_mul_alpha(tweak);
// //     }

// //     printf("\n=========================\n");
// // }


// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>
// #include <stdlib.h>

// #include "aes.h"

// #define BLOCK 16

// void print_block(char *name,uint8_t *b,int len)
// {
//     printf("%s : ",name);

//     for(int i=0;i<len;i++)
//         printf("%02X ",b[i]);

//     printf("\n");
// }

// void gf_mul_alpha(uint8_t *t)
// {
//     uint8_t carry = t[15] >> 7;

//     for(int i=15;i>0;i--)
//         t[i] = (t[i] << 1) | (t[i-1] >> 7);

//     t[0] <<= 1;

//     if(carry)
//         t[0] ^= 0x87;
// }

// void hex_to_bytes(char *hex,uint8_t *out,int bytes)
// {
//     for(int i=0;i<bytes;i++)
//         sscanf(hex+2*i,"%2hhx",&out[i]);
// }

// int main(int argc,char *argv[])
// {
//     if(argc!=2)
//     {
//         printf("Usage:\n");
//         printf("aes_xts.exe <hex_plaintext>\n");
//         return 0;
//     }

//     char *hex = argv[1];

//     int hex_len = strlen(hex);
//     int bytes = hex_len/2;

//     if(bytes%16!=0)
//     {
//         printf("Input must be multiple of 16 bytes\n");
//         return 0;
//     }

//     int blocks = bytes/16;

//     uint8_t plaintext[1024];
//     uint8_t ciphertext[1024];

//     hex_to_bytes(hex,plaintext,bytes);

//     uint8_t key1[16] =
//     {0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,
//      0x99,0x00,0xaa,0xbb,0xcc,0xdd,0xee,0xff};

//     uint8_t key2[16] =
//     {0x00,0x11,0x22,0x33,0x44,0x55,0x66,0x77,
//      0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff};

//     uint8_t sector[16] =
//     {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
//      0x10,0x00,0x00,0x00,0x00,0x00,0x02,0x0A};

//     struct AES_ctx ctx1,ctx2;

//     uint8_t tweak[16];
//     uint8_t tmp[16];

//     AES_init_ctx(&ctx1,key1);
//     AES_init_ctx(&ctx2,key2);

//     memcpy(tweak,sector,16);

//     AES_ECB_encrypt(&ctx2,tweak);

//     printf("\n===== AES-XTS DEBUG =====\n");

//     print_block("Initial T0",tweak,16);

//     for(int b=0;b<blocks;b++)
//     {
//         printf("\n------ BLOCK %d ------\n",b);

//         uint8_t *p = plaintext + b*16;
//         uint8_t *c = ciphertext + b*16;

//         print_block("P",p,16);
//         print_block("T",tweak,16);

//         for(int i=0;i<16;i++)
//             tmp[i] = p[i] ^ tweak[i];

//         print_block("X = P ^ T",tmp,16);

//         AES_ECB_encrypt(&ctx1,tmp);

//         print_block("Y = AES(X)",tmp,16);

//         for(int i=0;i<16;i++)
//             c[i] = tmp[i] ^ tweak[i];

//         print_block("C = Y ^ T",c,16);

//         if(b < blocks-1)
//         {
//             gf_mul_alpha(tweak);
//             print_block("Next tweak",tweak,16);
//         }
//     }

//     printf("\nFinal Ciphertext:\n");
//     print_block("C",ciphertext,bytes);

//     printf("\n=========================\n");

//     return 0;
// }

// #include <stdio.h>
// #include <string.h>

// #include "aes.h"
// #include "aes_xts_ref.h"

// static void print_block(const char *name,uint8_t *b,int len)
// {
//     printf("%s : ",name);

//     for(int i=0;i<len;i++)
//         printf("%02X ",b[i]);

//     printf("\n");
// }

// static void gf_mul_alpha(uint8_t *t)
// {
//     uint8_t carry = t[15] >> 7;

//     for(int i=15;i>0;i--)
//         t[i] = (t[i] << 1) | (t[i-1] >> 7);

//     t[0] <<= 1;

//     if(carry)
//         t[0] ^= 0x87;
// }

// void aes_xts_model(
//         aes_xts_cfg_t *cfg,
//         uint8_t *plaintext,
//         uint8_t *ciphertext)
// {
//     struct AES_ctx ctx1,ctx2;

//     uint8_t tweak[16];
//     uint8_t tmp[16];

//     int blocks = cfg->data_bytes / AES_BLOCK;

//     AES_init_ctx(&ctx1,cfg->key1);
//     AES_init_ctx(&ctx2,cfg->key2);

//     memcpy(tweak,cfg->sector,16);

//     AES_ECB_encrypt(&ctx2,tweak);

//     printf("\n===== AES-XTS DEBUG =====\n");

//     print_block("Initial T0",tweak,16);

//     for(int b=0;b<blocks;b++)
//     {
//         printf("\n------ BLOCK %d ------\n",b);

//         uint8_t *p = plaintext + b*16;
//         uint8_t *c = ciphertext + b*16;

//         print_block("P",p,16);
//         print_block("T",tweak,16);

//         for(int i=0;i<16;i++)
//             tmp[i] = p[i] ^ tweak[i];

//         print_block("X = P ^ T",tmp,16);

//         AES_ECB_encrypt(&ctx1,tmp);

//         print_block("Y = AES(X)",tmp,16);

//         for(int i=0;i<16;i++)
//             c[i] = tmp[i] ^ tweak[i];

//         print_block("C = Y ^ T",c,16);

//         if(b < blocks-1)
//         {
//             gf_mul_alpha(tweak);
//             print_block("Next tweak",tweak,16);
//         }
//     }

//     printf("\n=========================\n");
// }

#include <stdio.h>
#include <string.h>

#include "aes.h"
#include "aes_xts_ref.h"

static void print_block(const char *name,uint8_t *b,int len)
{
    printf("%s : ",name);

    for(int i=0;i<len;i++)
        printf("%02X ",b[i]);

    printf("\n");
}

static void gf_mul_alpha(uint8_t *t)
{
    uint8_t carry = t[15] >> 7;

    for(int i=15;i>0;i--)
        t[i] = (t[i] << 1) | (t[i-1] >> 7);

    t[0] <<= 1;

    if(carry)
        t[0] ^= 0x87;
}

// void aes_xts_model(
//         aes_xts_cfg_t *cfg,
//         uint8_t *input,
//         uint8_t *output)
// {
//     struct AES_ctx ctx1,ctx2;

//     uint8_t tweak[16];
//     uint8_t tmp[16];

//     int blocks = cfg->data_bytes / AES_BLOCK;

//     AES_init_ctx(&ctx1,cfg->key1);
//     AES_init_ctx(&ctx2,cfg->key2);

//     memcpy(tweak,cfg->sector,16);

//     AES_ECB_encrypt(&ctx2,tweak);

//     printf("\n===== AES-XTS DEBUG =====\n");

//     print_block("Initial T0",tweak,16);

//     for(int b=0;b<blocks;b++)
//     {
//         printf("\n------ BLOCK %d ------\n",b);

//         uint8_t *in  = input  + b*16;
//         uint8_t *out = output + b*16;

//         print_block("Input",in,16);
//         print_block("Tweak",tweak,16);

//         for(int i=0;i<16;i++)
//             tmp[i] = in[i] ^ tweak[i];

//         print_block("X = Input ^ T",tmp,16);

//         if(cfg->encrypt)
//             AES_ECB_encrypt(&ctx1,tmp);
//         else
//             AES_ECB_decrypt(&ctx1,tmp);

//         print_block("Y = AES(X)",tmp,16);

//         for(int i=0;i<16;i++)
//             out[i] = tmp[i] ^ tweak[i];

//         print_block("Output = Y ^ T",out,16);

//         if(b < blocks-1)
//         {
//             gf_mul_alpha(tweak);
//             print_block("Next Tweak",tweak,16);
//         }
//     }

//     printf("\n=========================\n");
// }
void aes_xts_model(
        aes_xts_cfg_t *cfg,
        uint8_t *input,
        uint8_t *output)
{
    struct AES_ctx ctx1, ctx2;

    uint8_t tweak[16];
    uint8_t tmp[16];

    int blocks = cfg->data_bytes / AES_BLOCK;

    AES_init_ctx(&ctx1,cfg->key1);
    AES_init_ctx(&ctx2,cfg->key2);

    memcpy(tweak, cfg->sector, 16);

    /* T0 = AES(K2, sector) */
    AES_ECB_encrypt(&ctx2, tweak);

    printf("\n===== AES-XTS DEBUG =====\n");
    print_block("Initial T0", tweak, 16);

    for(int b = 0; b < blocks; b++)
    {
        printf("\n------ BLOCK %d ------\n", b);

        uint8_t *in  = input  + b*16;
        uint8_t *out = output + b*16;

        print_block("Input", in, 16);
        print_block("Tweak", tweak, 16);

        for(int i = 0; i < 16; i++)
            tmp[i] = in[i] ^ tweak[i];

        print_block("X = Input ^ T", tmp, 16);

        if(cfg->encrypt)
            AES_ECB_encrypt(&ctx1, tmp);
        else
            AES_ECB_decrypt(&ctx1, tmp);

        print_block("Y = AES(X)", tmp, 16);

        for(int i = 0; i < 16; i++)
            out[i] = tmp[i] ^ tweak[i];

        print_block("Output = Y ^ T", out, 16);

        if(b < blocks - 1)
        {
            gf_mul_alpha(tweak);
            print_block("Next Tweak", tweak, 16);
        }
    }

    printf("\n=========================\n");
}