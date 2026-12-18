module read #(parameter n=6)
(
    input rinc,rclk,rrst_n,
    input [n-1:0]w2r,
    output [n-2:0]raddr,
    output reg [n-1:0]rptr_gray,
    output reg rempty
);

reg [n-1:0] rin;

reg [n-1:0]d1,d2;

wire [n-1:0]rptr_next,rgraynext;
wire rempty_val;

assign rptr_next=rin+(rinc & ~rempty);

assign rgraynext=(rptr_next>>1)^(rptr_next);
assign raddr=rin[n-2:0];

always @(posedge rclk or negedge rrst_n)begin
    if(!rrst_n)begin
        d1<=0;
        d2<=0;
    end

    else begin
    d1 <= w2r;
    d2 <= d1;
    end 
end 

always @(posedge rclk or negedge rrst_n)begin

if(!rrst_n)begin
        
        rin<=0;
        rptr_gray<=0;
        rempty<=1'b1;
        
    end

    else begin
    
        rin<=rptr_next;
        rptr_gray<=rgraynext;
        rempty<=rempty_val;

    end

end


assign rempty_val = (rgraynext==d2);

endmodule