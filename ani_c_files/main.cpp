
#include <iostream>

#include "middleman.h"
#include "write_controller.h"
#include "read_controller.h"

int main(int argc, char** argv)
{
    Verilated::commandArgs(argc, argv);

    Middleman middleman(10, 14);

    WriteController writer;
    ReadController reader;

    const unsigned int TOTAL_DATA = 100;

    std::cout << "\n===== ASYNCHRONOUS FIFO SIMULATION =====\n";

    // Reset the FIFO.
    middleman.reset();

    // Start both controllers.
    writer.start();
    reader.start();

    // Simulation loop.
    while (reader.get_successful_reads() +
           reader.get_errors() < TOTAL_DATA)
    {
        // Give requests and data to the middleman.
        middleman.set_write_request(
            writer.get_data() < TOTAL_DATA &&
            writer.write_request(),
            writer.get_data()
        );

        middleman.set_read_request(reader.read_request());

        // Advance simulation by one time unit.
        middleman.advance_time();

        // Notify writer when a write succeeds.
        if (middleman.write_was_accepted())
        {
            writer.write_accepted();
        }

        // Notify reader when a read succeeds.
        if (middleman.read_was_accepted())
        {
            reader.read_accepted(middleman.get_read_data());
        }
    }

    writer.stop();
    reader.stop();

    std::cout << "\n===== SIMULATION RESULTS =====\n";

    std::cout << "Successful reads : "
              << reader.get_successful_reads() << '\n';

    std::cout << "Errors           : "
              << reader.get_errors() << '\n';

    std::cout << "Simulation time  : "
              << middleman.get_time() << '\n';

    if (reader.get_errors() == 0)
        std::cout << "\nFIFO TEST PASSED!\n";
    else
        std::cout << "\nFIFO TEST FAILED!\n";

    return 0;
}
