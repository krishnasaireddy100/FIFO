module write #(parameter n=6)
(
    input winc,wclk,wrst_n,
    input [n-1:0]r2w,
    output reg [n-1:0]wptr_gray,
    output wire[n-2:0]waddr,
    output reg wfull
);
reg [n-1:0] win;

reg [n-1:0]d1,d2;

wire [n-1:0]wptr_next,wgraynext;
wire wfull_val;

assign wptr_next=win+(winc & ~wfull);

assign wgraynext=(wptr_next>>1)^(wptr_next);
assign waddr=win[n-2:0];

always @(posedge wclk or negedge wrst_n)begin
    if(!wrst_n)begin
        d1<=0;
        d2<=0;
    end

    else begin
    d1 <= r2w;
    d2 <= d1;
    end  
end
assign wfull_val = (wgraynext == {~d2[n-1:n-2],d2[n-3:0]});

always @(posedge wclk or negedge wrst_n)begin
    
    if(!wrst_n)begin
        
        win<=0;
        wptr_gray<=0;
        wfull<=0;
        
    end

    else begin
    
        win<=wptr_next;
        wptr_gray<=wgraynext;
        wfull<=wfull_val;

    end

end


endmodule