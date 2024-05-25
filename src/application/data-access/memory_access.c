#include "memory_access.h"
#include <memory/memory_repository.h>
#include "../status/status_interactor.h"

uint8_t access_memory_read(uint16_t address) {
    set_data_bus_in(true);
    set_write_signal(false);

    set_wait_signal(true);
    while (!request_memory_ready());
    set_wait_signal(true);
    set_ready_signal(true);

    // TODO RESET SIGNAL
    // TODO MAYBE FUNCTION POINTER FOR MEMORY ALLOCATION LATER

    return read_from_memory(address);
}

void access_memory_write(uint16_t address, uint8_t value) {
    set_data_bus_in(false);
    set_write_signal(true);

    set_wait_signal(true);
    while (!request_memory_ready());
    set_wait_signal(true);
    set_ready_signal(true);

    write_to_memory(address, value);
}