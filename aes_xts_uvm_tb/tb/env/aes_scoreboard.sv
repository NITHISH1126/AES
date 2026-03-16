class aes_scoreboard extends uvm_component;

uvm_analysis_imp #(axi_txn,aes_scoreboard) imp;

byte key1[32];
byte key2[32];
byte sector[16];

`uvm_component_utils(aes_scoreboard)

function new(string name,uvm_component parent);
 super.new(name,parent);
 imp = new("imp",this);
endfunction

function void write(axi_txn tr);

 byte plaintext[16];
 byte expected[16];

 for(int i=0;i<16;i++)
   plaintext[i] = tr.data[i*8 +:8];

 dpi_aes_xts_encrypt(plaintext,key1,key2,sector,expected);

 if(expected != tr.data)
   `uvm_error("AES","Ciphertext mismatch");

endfunction

endclass