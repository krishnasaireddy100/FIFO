
#ifndef WRITE_CONTROLLER_H
#define WRITE_CONTROLLER_H

#include <cstdint>

class WriteController {
private:
    uint32_t data;
    bool request;

public:
    WriteController();

    void start();

    bool write_request() const;

    uint32_t get_data() const;

    void write_accepted();

    void stop();
};

#endif
