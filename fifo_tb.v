`timescale 1ns/1ps

module tb_two_esps;
    parameter WIDTH = 8;  // Changed to 8-bit (byte-wide, realistic for ESP GPIOs)
    parameter DEPTH = 8;

    reg wclk = 0, rclk = 0;
    reg wrst_n = 0, rrst_n = 0;
    reg winc = 0, rinc = 0;
    reg [WIDTH-1:0] wdata = 0;

    wire [WIDTH-1:0] rdata;
    wire wfull, rempty;

    fifo #(.width(WIDTH), .depth(DEPTH)) uut (
        .wclk(wclk), .rclk(rclk),
        .winc(winc), .rinc(rinc),
        .wrst_n(wrst_n), .rrst_n(rrst_n),
        .wdata(wdata), .rdata(rdata),
        .wfull(wfull), .rempty(rempty)
    );

    // Different device speeds: ESP1 = 80 MHz (12.5ns), ESP2 = 20 MHz (50ns)
    always #6.25 wclk = ~wclk;
    always #25   rclk = ~rclk;

    integer tx_cnt = 0;
    integer rx_cnt = 0;
    integer errors = 0;
    reg [WIDTH-1:0] expected;

    // Reset sequence
    initial begin
        $dumpfile("esp_comm.vcd");
        $dumpvars(0, tb_two_esps);
        #60;
        wrst_n = 1;
        rrst_n = 1;
    end

    // ---------------- ESP1: Fast Transmitter ----------------
    initial begin
        wait(wrst_n == 1);
        for (tx_cnt = 0; tx_cnt < 20; tx_cnt = tx_cnt + 1) begin
            // Poll wfull just like ESP firmware: while(digitalRead(WFULL));
            @(negedge wclk);
            while (wfull) @(negedge wclk);

            wdata = tx_cnt[WIDTH-1:0] + 8'h10;
            winc  = 1;
            @(posedge wclk); // FIFO latches wdata on posedge wclk
            @(negedge wclk);
            winc  = 0;
        end
        $display("[ESP1] Finished sending %0d bytes.", tx_cnt);
    end

    // ---------------- ESP2: Slow Receiver ----------------
    initial begin
        wait(rrst_n == 1);
        for (rx_cnt = 0; rx_cnt < 20; rx_cnt = rx_cnt + 1) begin
            // Poll rempty just like ESP firmware: while(digitalRead(REMPTY));
            @(negedge rclk);
            while (rempty) @(negedge rclk);

            // mem.v uses combinational read, so rdata is valid right now
            expected = rx_cnt[WIDTH-1:0] + 8'h10;
            if (rdata !== expected) begin
                $display("ERROR at byte %0d: Expected %h, Got %h", rx_cnt, expected, rdata);
                errors = errors + 1;
            end else begin
                $display("[ESP2] Received byte %0d: %h (OK)", rx_cnt, rdata);
            end

            // Pulse rinc to pop the byte and advance the read pointer
            rinc = 1;
            @(posedge rclk);
            @(negedge rclk);
            rinc = 0;
        end

        $display("--- TEST COMPLETE: %0d errors ---", errors);
        #100 $finish;
    end
endmodule