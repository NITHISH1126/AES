class aes_scoreboard extends uvm_component;

uvm_analysis_imp #(axi_txn,aes_scoreboard) imp;

`uvm_component_utils(aes_scoreboard)

function new(string name,uvm_component parent);
 super.new(name,parent);
 imp=new("imp",this);
endfunction

function void write(axi_txn tr);

 // compare with AES reference model
 // placeholder

 `uvm_info("AES_SB",$sformatf("Data=%h",tr.data),UVM_LOW);

endfunction

endclass