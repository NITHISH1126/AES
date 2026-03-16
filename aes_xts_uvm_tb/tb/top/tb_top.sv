        // `timescale 1ns/1ps

        // module tb_top;

        // import uvm_pkg::*;
        // import tb_pkg::*;

        // logic clk;

        // initial clk = 0;
        // always #5 clk = ~clk;

        // axi_if axi_master_if(clk);
        // axi_if axi_slave_if(clk);

        // apb_if apb_cfg_if(clk);

        // initial begin
        // run_test();
        // end

        // endmodule
        
module tb_top;

import uvm_pkg::*;
import tb_pkg::*;

bit clk;

always #5 clk = ~clk;

axi_if axi_master(clk);
axi_if axi_slave(clk);

aes_xts_wrapper DUT
(
 .clk(clk),

 .s_axi_addr (axi_master.addr),
 .s_axi_wdata(axi_master.wdata),

 .m_axi_rdata(axi_slave.rdata)
);

axi_memory MEM
(
 .clk(clk),
 .write(axi_slave.write),
 .addr(axi_slave.addr),
 .wdata(axi_slave.wdata),
 .rdata(axi_slave.rdata)
);

initial
begin
 run_test("aes_base_test");
end

endmodule