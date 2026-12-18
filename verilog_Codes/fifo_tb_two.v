`timescale 1ns/1ps

module tb;

  parameter width = 32;
  parameter depth = 8;
  parameter n = 4;  // depth 8: 3 address bits + 1 wrap bit

  reg rrst_n = 0, wrst_n = 0;
  reg wclk = 0, rclk = 0;
  reg winc = 0, rinc = 0;
  reg [width-1:0] wdata = 0;

  wire [width-1:0] rdata;
  wire wfull, rempty;

  fifo #(.width(width), .depth(depth), .n(n)) FIFO (
    .wclk(wclk),
    .rclk(rclk),
    .wdata(wdata),
    .rdata(rdata),
    .wfull(wfull),
    .rempty(rempty),
    .rrst_n(rrst_n),
    .wrst_n(wrst_n),
    .winc(winc),
    .rinc(rinc)
  );

  // Different clock periods.
  always #1 rclk = ~rclk;
  always #3 wclk = ~wclk;

  // Verilog-2001 fixed-size scoreboard.
  reg [width-1:0] expected [0:depth-1];
  integer head, tail, count;
  integer i;
  reg [width-1:0] compare_value;

  initial begin
    head = 0;
    tail = 0;
    count = 0;
    $dumpfile("fifo.vcd");
    $dumpvars(0, tb);
  end

  // Record each accepted write.
  always @(posedge wclk) begin
    if (!wrst_n) begin
      head = 0;
      tail = 0;
      count = 0;
    end else if (winc && !wfull) begin
      if (count >= depth)
        $fatal(1, "Scoreboard overflow");

      expected[tail] = wdata;
      tail = (tail + 1) % depth;
      count = count + 1;
    end
  end

  // Check each accepted read. rdata is asynchronous, so it contains
  // the current head word before the read pointer advances at this edge.
  always @(posedge rclk) begin
    if (rrst_n && rinc && !rempty) begin
      if (count <= 0)
        $fatal(1, "Scoreboard underflow");

      compare_value = expected[head];

      if (rdata !== compare_value)
        $fatal(1, "Data mismatch: expected %h, got %h at time %0t",
               compare_value, rdata, $time);

      head = (head + 1) % depth;
      count = count - 1;
    end
  end

  task write_one;
    input [width-1:0] data;
    begin
      @(negedge wclk);
      while (wfull)
        @(negedge wclk);

      wdata = data;
      winc = 1;

      @(negedge wclk);
      winc = 0;
    end
  endtask

  task read_one;
    begin
      @(negedge rclk);
      while (rempty)
        @(negedge rclk);

      rinc = 1;

      @(negedge rclk);
      rinc = 0;
    end
  endtask

  // Global timeout.
  initial begin
    #10000;
    $fatal(1, "Test timed out");
  end

  initial begin
    // Reset both clock domains.
    repeat (4) @(negedge wclk);
    wrst_n = 1;
    rrst_n = 1;

    // Allow synchronized pointers and flags to settle.
    repeat (5) @(negedge rclk);

    if (!rempty)
      $fatal(1, "FIFO should be empty after reset");

    // Attempt reads while empty; they should be ignored.
    @(negedge rclk);
    rinc = 1;
    repeat (2) @(negedge rclk);
    rinc = 0;

    if (!rempty)
      $fatal(1, "Empty read should not advance the read pointer");

    // Fill the FIFO with distinct data patterns.
    write_one(32'h00000000);
    write_one(32'hFFFFFFFF);
    write_one(32'hAAAAAAAA);
    write_one(32'h55555555);
    write_one(32'h80000001);
    write_one(32'h12345678);
    write_one(32'hDEADBEEF);
    write_one(32'hCAFEBABE);

    wait (wfull);
    repeat (5) @(negedge rclk);

    if (!wfull)
      $fatal(1, "FIFO should be full");

    // Attempt writes while full; they should be ignored.
    @(negedge wclk);
    wdata = 32'hBAD0BAD0;
    winc = 1;
    repeat (3) @(negedge wclk);
    winc = 0;

    // Read the original eight words in FIFO order.
    for (i = 0; i < depth; i = i + 1)
      read_one;

    // Wait for the read pointer to synchronize to the write domain.
    repeat (5) @(negedge wclk);

    if (!rempty)
      $fatal(1, "FIFO should be empty after draining");

    // Attempt a read while empty again; it should be ignored.
    @(negedge rclk);
    rinc = 1;
    repeat (3) @(negedge rclk);
    rinc = 0;

    // Write two words, then overlap a read and a write.
    write_one(32'h13579BDF);
    wait (!rempty);

    fork
      write_one(32'h2468ACE0);
      read_one;
    join

    // Drain until every accepted write has been checked.
    while (count > 0)
      read_one;

    // Allow the empty flag to update after the final read.
    repeat (5) @(negedge rclk);

    if (!rempty)
      $fatal(1, "FIFO should be empty after final drain");

    if (count != 0)
      $fatal(1, "Scoreboard has %0d unread item(s)", count);

    $display("PASS: FIFO tests completed");
    $finish;
  end

endmodule