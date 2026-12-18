
#include "write_controller.h"

WriteController::WriteController()
{
    data = 0;
    request = false;
}

void WriteController::start()
{
    request = true;
}

bool WriteController::write_request() const
{
    return request;
}

uint32_t WriteController::get_data() const
{
    return data;
}

void WriteController::write_accepted()
{
    data++;
}

void WriteController::stop()
{
    request = false;
}
