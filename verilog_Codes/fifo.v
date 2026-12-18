module fifo #(parameter width= 32, depth=8,n = $clog2(depth) + 1)

(
    input wclk,rclk,rinc ,winc,rrst_n,wrst_n,
    input [width-1:0]wdata,
    output [width-1:0]rdata,
    output wfull,rempty
);

wire wclken;
wire [n-2:0] waddr ,  raddr;
wire [n-1:0] wptr_gray;
wire [n-1:0]rptr_gray;

assign wclken = (winc & ~wfull);

memory #(.width(width),.depth(depth),.n(n))
 Memory (wdata,wclken,wclk,waddr,raddr,rdata);

write #(.n(n))
 Write ( winc,wclk,wrst_n,rptr_gray,wptr_gray,waddr,wfull);

read #(.n(n))
 Read (rinc,rclk,rrst_n, wptr_gray,raddr,rptr_gray,rempty);

endmodule