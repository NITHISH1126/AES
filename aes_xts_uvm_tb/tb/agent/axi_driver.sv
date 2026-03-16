class axi_driver extends uvm_driver #(axi_txn);

virtual axi_if vif;

`uvm_component_utils(axi_driver)

function new(string name, uvm_component parent);
 super.new(name,parent);
endfunction

task run_phase(uvm_phase phase);

 axi_txn tr;

 forever begin

   seq_item_port.get_next_item(tr);

   vif.addr  <= tr.addr;
   vif.valid <= 1;

   if(tr.write)
     vif.wdata <= tr.data;

   @(posedge vif.clk);

   vif.valid <= 0;

   seq_item_port.item_done();

 end

endtask

endclass