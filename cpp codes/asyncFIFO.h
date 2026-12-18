#ifndef ASYNC_FIFO_H
#define ASYNC_FIFO_H

#include <stdint.h>

// Direct 1-to-1 C++ port of fifo.v, mem.v, write.v, read.v (8-bit wide, depth 8)
class AsyncFIFO {
public:
    static const uint8_t DEPTH     = 8;
    static const uint8_t N         = 4;     // $clog2(8) + 1
    static const uint8_t PTR_MASK  = 0x0F;  // (1 << N) - 1
    static const uint8_t ADDR_MASK = 0x07;  // (1 << (N - 1)) - 1
    static const uint8_t MSB2_MASK = 0x0C;  // Top 2 bits for wfull check

    bool wfull;
    bool rempty;

    AsyncFIFO() { reset(); }

    void reset() {
        win = 0; wptr_gray = 0; wfull = false; wd1 = 0; wd2 = 0;
        rin = 0; rptr_gray = 0; rempty = true; rd1 = 0; rd2 = 0;
        for (uint8_t i = 0; i < DEPTH; i++) mem[i] = 0;
    }

    // Combinational read: assign rdata = mem[raddr];
    uint8_t rdata() const {
        return mem[rin & ADDR_MASK];
    }

    // Rising edge of wclk (write.v + mem.v)
    void tickWrite(bool winc, uint8_t wdata) {
        bool wclken       = winc && !wfull;
        uint8_t waddr     = win & ADDR_MASK;
        uint8_t wptr_next = (win + (wclken ? 1 : 0)) & PTR_MASK;
        uint8_t wgraynext = (wptr_next >> 1) ^ wptr_next;
        bool wfull_val    = (wgraynext == ((wd2 ^ MSB2_MASK) & PTR_MASK));

        // Non-blocking register updates
        if (wclken) mem[waddr] = wdata;
        wd2       = wd1;
        wd1       = rptr_gray;
        win       = wptr_next;
        wptr_gray = wgraynext;
        wfull     = wfull_val;
    }

    // Rising edge of rclk (read.v)
    void tickRead(bool rinc) {
        uint8_t rptr_next = (rin + ((rinc && !rempty) ? 1 : 0)) & PTR_MASK;
        uint8_t rgraynext = (rptr_next >> 1) ^ rptr_next;
        bool rempty_val   = (rgraynext == rd2);

        // Non-blocking register updates
        rd2       = rd1;
        rd1       = wptr_gray;
        rin       = rptr_next;
        rptr_gray = rgraynext;
        rempty    = rempty_val;
    }

private:
    uint8_t mem[DEPTH];
    uint8_t win, wptr_gray, wd1, wd2;
    uint8_t rin, rptr_gray, rd1, rd2;
};

#endif