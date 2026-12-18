
#include "middleman.h"

Middleman::Middleman(int w_period, int r_period)
{
    fifo = new Vfifo();

    sim_time = 0;
    write_period = w_period;
    read_period = r_period;

    write_accepted_flag = false;
    read_accepted_flag = false;
    read_sample = 0;

    fifo->wclk = 0;
    fifo->rclk = 0;
    fifo->wrst_n = 0;
    fifo->rrst_n = 0;
    fifo->winc = 0;
    fifo->rinc = 0;
    fifo->wdata = 0;

    fifo->eval();
}

Middleman::~Middleman()
{
    delete fifo;
}

void Middleman::reset()
{
    fifo->wclk = 0;
    fifo->rclk = 0;
    fifo->wrst_n = 0;
    fifo->rrst_n = 0;
    fifo->winc = 0;
    fifo->rinc = 0;

    fifo->eval();

    for (int i = 0; i < 4; i++)
        advance_time();

    fifo->wclk = 0;
    fifo->rclk = 0;
    fifo->eval();

    fifo->wrst_n = 1;
    fifo->rrst_n = 1;
    fifo->eval();
}

void Middleman::set_write_request(bool enable, uint32_t data)
{
    fifo->winc = enable;
    fifo->wdata = data;
    fifo->eval();
}

void Middleman::set_read_request(bool enable)
{
    fifo->rinc = enable;
    fifo->eval();
}

void Middleman::advance_time()
{
    sim_time++;

    bool old_wclk = fifo->wclk;
    bool old_rclk = fifo->rclk;

    bool new_wclk =
        ((sim_time % write_period) < (write_period / 2));

    bool new_rclk =
        ((sim_time % read_period) < (read_period / 2));

    write_accepted_flag = false;
    read_accepted_flag = false;

    // Check acceptance before the active clock edges.
    if (!old_wclk && new_wclk)
        write_accepted_flag = fifo->winc && !fifo->wfull;

    if (!old_rclk && new_rclk) {
        read_accepted_flag = fifo->rinc && !fifo->rempty;

        if (read_accepted_flag)
            read_sample = fifo->rdata;
    }

    fifo->wclk = new_wclk;
    fifo->rclk = new_rclk;

    fifo->eval();
}

bool Middleman::write_was_accepted() const
{
    return write_accepted_flag;
}

bool Middleman::read_was_accepted() const
{
    return read_accepted_flag;
}

bool Middleman::is_full() const
{
    return fifo->wfull;
}

bool Middleman::is_empty() const
{
    return fifo->rempty;
}

uint32_t Middleman::get_read_data() const
{
    return read_sample;
}

unsigned long long Middleman::get_time() const
{
    return sim_time;
}
