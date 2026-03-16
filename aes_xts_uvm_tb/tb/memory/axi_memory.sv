module axi_memory
(
 input clk,
 input write,
 input [31:0] addr,
 input [127:0] wdata,
 output reg [127:0] rdata
);

reg [127:0] mem [0:1023];

always @(posedge clk)
begin
 if(write)
   mem[addr] <= wdata;

 rdata <= mem[addr];
end

endmodule