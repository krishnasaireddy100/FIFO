
#ifndef READ_CONTROLLER_H
#define READ_CONTROLLER_H

#include <cstdint>

class ReadController {
private:
    uint32_t expected_data;
    bool request;
    unsigned int successful_reads;
    unsigned int errors;

public:
    ReadController();

    void start();

    bool read_request() const;

    void read_accepted(uint32_t received_data);

    void stop();

    unsigned int get_successful_reads() const;

    unsigned int get_errors() const;
};

#endif
