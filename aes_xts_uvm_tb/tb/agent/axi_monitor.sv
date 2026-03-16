class axi_monitor extends uvm_monitor;

virtual axi_if vif;

uvm_analysis_port #(axi_txn) ap;

`uvm_component_utils(axi_monitor)

function new(string name,uvm_component parent);
 super.new(name,parent);
 ap=new("ap",this);
endfunction

task run_phase(uvm_phase phase);

 axi_txn tr;

 forever begin

  @(posedge vif.clk);

  if(vif.valid) begin

    tr = axi_txn::type_id::create("tr");

    tr.addr = vif.addr;
    tr.data = vif.wdata;

    ap.write(tr);

  end

 end

endtask

endclass