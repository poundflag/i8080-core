#include "register_pair_handler.h"
#include "../register/register_handler.h"
#include "register_pair.h"

struct Register_Pair register_pair_array[PAIR_ENUM_SIZE] = {
    {.low = REG_A, .high = REG_F}, {.low = REG_B, .high = REG_C}, {.low = REG_D, .high = REG_E}, {.low = REG_H, .high = REG_L}};

uint16_t get_register_pair(Register_Pair_Enum source) {
    //if (source < PAIR_ENUM_SIZE) {
        return get_register(register_pair_array[source].high) | (get_register(register_pair_array[source].low) << 8);
    /*} else if (source == PAIR_SP) {
        return get_stack_pointer();
    }*/
    // return 0;
}

void set_register_pair(Register_Pair_Enum source, uint16_t value) {
    if (source < PAIR_ENUM_SIZE) {
        set_register(register_pair_array[source].high, value & 0xFF);
        set_register(register_pair_array[source].low, (value >> 8) & 0xFF);
    }
    if (source == PAIR_PSW) {
        set_register_bit(REG_F, 5, false);
        set_register_bit(REG_F, 1, true);
        set_register_bit(REG_F, 3, false);
    /*} else if (source == PAIR_SP) {
        set_stack_pointer(value);*/
    }
}