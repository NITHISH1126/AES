interface axi_if(input logic ACLK);

logic ARESETn;

// Write address
logic [31:0] AWADDR;
logic AWVALID;
logic AWREADY;

// Write data
logic [127:0] WDATA;
logic WVALID;
logic WREADY;

// Write response
logic BVALID;
logic BREADY;

// Read address
logic [31:0] ARADDR;
logic ARVALID;
logic ARREADY;

// Read data
logic [127:0] RDATA;
logic RVALID;
logic RREADY;

endinterface