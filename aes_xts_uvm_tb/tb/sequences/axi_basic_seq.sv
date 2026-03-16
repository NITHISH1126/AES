class axi_basic_seq extends uvm_sequence #(axi_txn);

`uvm_object_utils(axi_basic_seq)

task body();

 axi_txn tr;

 repeat(10) begin

   tr = axi_txn::type_id::create("tr");

   assert(tr.randomize());

   start_item(tr);
   finish_item(tr);

 end

endtask

endclass