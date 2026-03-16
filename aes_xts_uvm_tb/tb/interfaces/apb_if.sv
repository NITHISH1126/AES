interface apb_if(input logic PCLK);

logic PRESETn;

logic [31:0] PADDR;
logic PSEL;
logic PENABLE;
logic PWRITE;
logic [31:0] PWDATA;

logic [31:0] PRDATA;
logic PREADY;

endinterface