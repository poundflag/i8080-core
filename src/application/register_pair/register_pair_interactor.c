#include "register_pair_interactor.h"
#include <register/register_handler.h>
#include <stack/stack_handler.h>
#include <register_pair/register_pair_handler.h>

uint16_t get_register_pair(Register_Pair_Enum source) {
    if (source < PAIR_ENUM_SIZE) {
        return read_register_pair(source);
    } else if (source == PAIR_SP) {
        return get_stack_pointer();
    }
    return 0;
}

void set_register_pair(Register_Pair_Enum source, uint16_t value) {
    if (source < PAIR_ENUM_SIZE) {
        write_register_pair(source, value);
    }
    if (source == PAIR_PSW) {
        set_register_bit(REG_F, 5, false);
        set_register_bit(REG_F, 1, true);
        set_register_bit(REG_F, 3, false);
    } else if (source == PAIR_SP) {
        set_stack_pointer(value);
    }
}