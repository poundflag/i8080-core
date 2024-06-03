#include "register_pair_handler.h"
#include "../register/register_handler.h"
#include "register_pair.h"

struct Register_Pair register_pair_array[PAIR_ENUM_SIZE] = {
    {.low = REG_A, .high = REG_F}, {.low = REG_B, .high = REG_C}, {.low = REG_D, .high = REG_E}, {.low = REG_H, .high = REG_L}};

uint16_t read_register_pair(Register_Pair_Enum source) {
    if (source < PAIR_ENUM_SIZE) {
        return read_register(register_pair_array[source].high) | (read_register(register_pair_array[source].low) << 8);
    }
    return 0;
}

void write_register_pair(Register_Pair_Enum source, uint16_t value) {
    if (source < PAIR_ENUM_SIZE) {
        write_register(register_pair_array[source].high, value & 0xFF);
        write_register(register_pair_array[source].low, (value >> 8) & 0xFF);
    }
}