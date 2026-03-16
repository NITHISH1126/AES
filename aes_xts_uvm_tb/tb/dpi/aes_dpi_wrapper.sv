#include <stdint.h>
#include "aes_xts_ref.h"

void dpi_aes_xts_encrypt
(
 unsigned char plaintext[16],
 unsigned char key1[32],
 unsigned char key2[32],
 unsigned char sector[16],
 unsigned char ciphertext[16]
)
{
 aes_xts_encrypt_block(
     plaintext,
     key1,
     key2,
     sector,
     ciphertext
 );
}