package aes_xts_dpi_pkg;

import "DPI-C" function void aes_xts_encrypt(
    input  byte plaintext[16],
    input  byte key1[32],
    input  byte key2[32],
    input  byte sector[16],
    output byte ciphertext[16]
);

endpackage