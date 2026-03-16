// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>

// #include "aes_xts_ref.h"

// static void hex_to_bytes(char *hex,uint8_t *out,int bytes)
// {
//     for(int i=0;i<bytes;i++)
//         sscanf(hex+2*i,"%2hhx",&out[i]);
// }

// static void print_block(uint8_t *b,int len)
// {
//     for(int i=0;i<len;i++)
//         printf("%02X",b[i]);

//     printf("\n");
// }

// int main(int argc,char *argv[])
// {
//     if(argc != 3)
//         {
//     printf("\nUsage:\n");
//     printf("Encrypt : aes_xts.exe 1 <hexdata>\n");
//     printf("Decrypt : aes_xts.exe 0 <hexdata>\n\n");
//     return 0;
//         }

//     //char *hex = argv[1];
//     int encrypt = atoi(argv[1]);
//     char *hex = argv[2];

//     int hex_len = strlen(hex);
//     int bytes = hex_len/2;

//     if(bytes % 16 != 0)
//     {
//         printf("Input must be multiple of 16 bytes\n");
//         return 0;
//     }

//     uint8_t plaintext[1024];
//     uint8_t ciphertext[1024];

//     hex_to_bytes(hex,plaintext,bytes);

//     aes_xts_cfg_t cfg;

//     memcpy(cfg.key1,(uint8_t[]){
//         0x11,0x22,0x33,0x44,
//         0x55,0x66,0x77,0x88,
//         0x99,0x00,0xaa,0xbb,
//         0xcc,0xdd,0xee,0xff},16);

//     memcpy(cfg.key2,(uint8_t[]){
//         0x00,0x11,0x22,0x33,
//         0x44,0x55,0x66,0x77,
//         0x88,0x99,0xaa,0xbb,
//         0xcc,0xdd,0xee,0xff},16);

//     memcpy(cfg.sector,(uint8_t[]){
//         0x00,0x00,0x00,0x00,
//         0x00,0x00,0x00,0x00,
//         0x10,0x00,0x00,0x00,
//         0x00,0x00,0x02,0x0A},16);

//     cfg.data_bytes = bytes;

//     printf("\nInput:\n");
//     print_block(plaintext,bytes);

//     aes_xts_model(&cfg,plaintext,ciphertext);

//     printf("\nFinal Ciphertext:\n");
//     print_block(ciphertext,bytes);

//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aes_xts_ref.h"

static void hex_to_bytes(char *hex,uint8_t *out,int bytes)
{
    for(int i=0;i<bytes;i++)
        sscanf(hex+2*i,"%2hhx",&out[i]);
}

static void print_block(uint8_t *b,int len)
{
    for(int i=0;i<len;i++)
    
        printf("%02X",b[i]);

    printf("\n");
}

int main(int argc,char *argv[])
{
    if(argc != 4)
    {
        printf("\nUsage:\n");
        printf("Encrypt : aes_xts.exe 1 <128/256> <hexdata>\n");
        printf("Decrypt : aes_xts.exe 0 <128/256> <hexdata>\n\n");
        return 0;
    }

    int encrypt = atoi(argv[1]);
    int keybits = atoi(argv[2]);
    char *hex = argv[3];

    int hex_len = strlen(hex);
    int bytes = hex_len/2;

    if(bytes % 16 != 0)
    {
        printf("Data must be multiple of 16 bytes\n");
        return 0;
    }

    uint8_t input[1024];
    uint8_t output[1024];

    hex_to_bytes(hex,input,bytes);

    aes_xts_cfg_t cfg;

    // memcpy(cfg.key1,(uint8_t[]){
    //     0x11,0x22,0x33,0x44,
    //     0x55,0x66,0x77,0x88,
    //     0x99,0x00,0xaa,0xbb,
    //     0xcc,0xdd,0xee,0xff},16);
    //      memcpy(cfg.key2,(uint8_t[]){
        // 0x00,0x11,0x22,0x33,
        // 0x44,0x55,0x66,0x77,
        // 0x88,0x99,0xaa,0xbb,
        // 0xcc,0xdd,0xee,0xff},16);
        // memcpy(cfg.sector,(uint8_t[]){
        // 0x00,0x00,0x00,0x00,
        // 0x00,0x00,0x00,0x00,
        // 0x10,0x00,0x00,0x00,
        // 0x00,0x00,0x02,0x0A},16);
    

    if(keybits == 128)
    {
        cfg.key_bytes = 16;

        memcpy(cfg.key1,(uint8_t[]){
        0x00,0x01,0x02,0x03,
        0x04,0x05,0x06,0x07,
        0x08,0x09,0x0A,0x0B,
        0x0C,0x0D,0x0E,0x0F},16);

        memcpy(cfg.key2,(uint8_t[]){
        0x10,0x11,0x12,0x13,
        0x14,0x15,0x16,0x17,
        0x18,0x19,0x1A,0x1B,
        0x1C,0x1D,0x1E,0x1F},16);
    }
    else if(keybits == 256)
    {
        cfg.key_bytes = 32;

        memcpy(cfg.key1,(uint8_t[]){
        0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,
        0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,
        0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,
        0x18,0x19,0x1A,0x1B,0x1C,0x1D,0x1E,0x1F},32);

        memcpy(cfg.key2,(uint8_t[]){
        0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,
        0x28,0x29,0x2A,0x2B,0x2C,0x2D,0x2E,0x2F,
        0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,
        0x38,0x39,0x3A,0x3B,0x3C,0x3D,0x3E,0x3F},32);
    }
    else
    {
        printf("Key size must be 128 or 256\n");
        return 0;
    }
    // memcpy(cfg.key1,(uint8_t[]){
    // 0x00,0x01,0x02,0x03,
    // 0x04,0x05,0x06,0x07,
    // 0x08,0x09,0x0A,0x0B,
    // 0x0C,0x0D,0x0E,0x0F},16);

    // memcpy(cfg.key2,(uint8_t[]){
    // 0x10,0x11,0x12,0x13,
    // 0x14,0x15,0x16,0x17,
    // 0x18,0x19,0x1A,0x1B,
    // 0x1C,0x1D,0x1E,0x1F},16);
    
    memcpy(cfg.sector,(uint8_t[]){
    0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00},16);
    

    cfg.data_bytes = bytes;
    cfg.encrypt = encrypt;

    printf("\nInput Data:\n");
    print_block(input,bytes);

    aes_xts_model(&cfg,input,output);

    printf("\nFinal Output:\n");
    print_block(output,bytes);

    return 0;
}

