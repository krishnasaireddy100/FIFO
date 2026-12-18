
#include "read_controller.h"
#include <iostream>

ReadController::ReadController()
{
    expected_data = 0;
    request = false;
    successful_reads = 0;
    errors = 0;
}

void ReadController::start()
{
    request = true;
}

bool ReadController::read_request() const
{
    return request;
}

void ReadController::read_accepted(uint32_t received_data)
{
    if (received_data == expected_data)
    {
        successful_reads++;

        std::cout << "[READ] Received: "
                  << received_data << " - PASS\n";
    }
    else
    {
        errors++;

        std::cout << "[READ] Expected: "
                  << expected_data
                  << ", Received: "
                  << received_data
                  << " - ERROR\n";
    }

    expected_data++;
}

void ReadController::stop()
{
    request = false;
}

unsigned int ReadController::get_successful_reads() const
{
    return successful_reads;
}

unsigned int ReadController::get_errors() const
{
    return errors;
}
