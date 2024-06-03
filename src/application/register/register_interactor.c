#include "register_interactor.h"
#include <register/register_handler.h>
#include "../data_access/memory_access.h"
#include "../register_pair/register_pair_interactor.h"

uint8_t get_register(Register_Enum source) {
    if (source == REG_M) {
        return access_memory_read(get_register_pair(PAIR_H));
    }
    return read_register(source);
}

void set_register(Register_Enum destination, uint8_t value) {
    if (destination == REG_M) {
        access_memory_write(get_register_pair(PAIR_H), value);
    } else {
        write_register(destination, value);
    }
}