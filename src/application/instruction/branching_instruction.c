#include "branching_instruction.h"
#include "../stack/stack_handler.h"
#include "../data_access/memory_access.h"
#include <program_counter/program_counter_handler.h>
#include <register/register_handler.h>
#include <register/flag_register_enum.h>
#include "../register_pair/register_pair_interactor.h"
#include <stdint.h>

void jmp() {
    uint16_t temporary_address = 0;
    increment_program_counter();
    temporary_address = access_memory_read(get_program_counter());
    increment_program_counter();
    temporary_address |= access_memory_read(get_program_counter()) << 8;
    set_program_counter(temporary_address - 1);
}

bool condition_success(Condition condition) {
    switch (condition) {
    case COND_CARRY:
        return get_register_bit(REG_F, CARRY) == true;
    case COND_NO_CARRY:
        return get_register_bit(REG_F, CARRY) == false;
    case COND_MINUS:
        return get_register_bit(REG_F, SIGNED) == true;
    case COND_POSITIVE:
        return get_register_bit(REG_F, SIGNED) == false;
    case COND_PARITY_EVEN:
        return get_register_bit(REG_F, PARITY) == true;
    case COND_PARITY_ODD:
        return get_register_bit(REG_F, PARITY) == false;
    case COND_ZERO:
        return get_register_bit(REG_F, ZERO) == true;
    case COND_NOT_ZERO:
        return get_register_bit(REG_F, ZERO) == false;
    default:
        break;
    }
    return false;
}

void jmp_conditional(Condition condition) {
    uint16_t temporary_address = 0;
    increment_program_counter();
    temporary_address = access_memory_read(get_program_counter());
    increment_program_counter();
    temporary_address |= access_memory_read(get_program_counter()) << 8;
    if (condition_success(condition)) {
        set_program_counter(temporary_address - 1);
    }
}

void call() {
    uint16_t temporary_address = 0;
    increment_program_counter();
    temporary_address = access_memory_read(get_program_counter());
    increment_program_counter();
    temporary_address |= access_memory_read(get_program_counter()) << 8;
    push_word(get_program_counter() + 1);
    set_program_counter(temporary_address - 1);        
}

void call_conditional(Condition condition) {
    uint16_t temporary_address = 0;
    increment_program_counter();
    temporary_address = access_memory_read(get_program_counter());
    increment_program_counter();
    temporary_address |= access_memory_read(get_program_counter()) << 8;
    if (condition_success(condition)) {
        push_word(get_program_counter() + 1);
        set_program_counter(temporary_address - 1);
    }      
}

void ret() {
    set_program_counter(pull_word() - 1);
}

void ret_conditional(Condition condition) {
    if (condition_success(condition)) {
        set_program_counter(pull_word() - 1);
    }
}

void pchl() {
    set_program_counter(get_register_pair(PAIR_H) - 1);
}
