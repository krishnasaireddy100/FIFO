
#ifndef MIDDLEMAN_H
#define MIDDLEMAN_H

#include "Vfifo.h"
#include "verilated.h"
#include <cstdint>

class Middleman {
private:
    Vfifo* fifo;

    unsigned long long sim_time;

    int write_period;
    int read_period;

    bool write_accepted_flag;
    bool read_accepted_flag;
    uint32_t read_sample;

public:
    Middleman(int w_period = 10, int r_period = 14);
    ~Middleman();

    void reset();

    void set_write_request(bool enable, uint32_t data);
    void set_read_request(bool enable);

    void advance_time();

    bool write_was_accepted() const;
    bool read_was_accepted() const;

    bool is_full() const;
    bool is_empty() const;

    uint32_t get_read_data() const;
    unsigned long long get_time() const;
};

#endif
