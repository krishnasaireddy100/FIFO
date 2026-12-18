

module memory #(parameter width=8,parameter depth=16,parameter n=5)
(
    input [width-1:0]wdata,

    input wclken,wclk,

    input [n-2:0]waddr,raddr,

    output [width-1 :0]rdata
);
reg [width-1:0]mem[0:depth-1];

assign rdata = mem[raddr];

always @(posedge wclk)begin
    if(wclken) mem[waddr]<=wdata;   
end

endmodule


