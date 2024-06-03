#include "logical_instruction.h"
#include <io/io_repository.h>
#include "../stack/stack_handler.h"
#include "../data_access/memory_access.h"
#include <program_counter/program_counter_handler.h>
#include "../register_pair/register_pair_interactor.h"
#include <register/register_handler.h>
#include <cpu_status_interactor.h>
#include <stdint.h>

void mov(Register_Enum destination, Register_Enum source) {
    set_register(destination, get_register(source));
}

void mvi(Register_Enum destination) {
    increment_program_counter();
    set_register(destination, access_memory_read(get_program_counter()));    
}

void lxi(Register_Pair_Enum destination) {
    increment_program_counter();
    set_register_pair(destination, access_memory_read(get_program_counter()));
    increment_program_counter();
    set_register_pair(destination, (access_memory_read(get_program_counter()) << 8) | get_register_pair(destination));
}

void lda() {
    uint16_t temporary_address = 0;
    increment_program_counter();
    temporary_address = access_memory_read(get_program_counter());
    increment_program_counter();
    temporary_address |= access_memory_read(get_program_counter()) << 8;
    set_register(REG_A, access_memory_read(temporary_address));
}

void sta() {
    uint16_t temporary_address = 0;
    increment_program_counter();
    temporary_address = access_memory_read(get_program_counter());   
    increment_program_counter();
    temporary_address |= access_memory_read(get_program_counter()) << 8;
    access_memory_write(temporary_address, get_register(REG_A));
}

void lhld() {
    uint16_t temporary_address = 0;
    increment_program_counter();
    temporary_address = access_memory_read(get_program_counter());   
    increment_program_counter();
    temporary_address |= access_memory_read(get_program_counter()) << 8;
    set_register(REG_L, access_memory_read(temporary_address));
    set_register(REG_H, access_memory_read(temporary_address+1));        
}

void shld() {
    uint16_t temporary_address = 0;
    increment_program_counter();
    temporary_address = access_memory_read(get_program_counter());   
    increment_program_counter();
    temporary_address |= access_memory_read(get_program_counter()) << 8;
    access_memory_write(temporary_address, get_register(REG_L));
    access_memory_write(temporary_address + 1, get_register(REG_H));
}

void ldax(Register_Pair_Enum indirect_pair) {
    uint16_t temporary_address = get_register_pair(indirect_pair);
    set_register(REG_A, access_memory_read(temporary_address));
}

void stax(Register_Pair_Enum indirect_pair) {
    uint16_t temporary_address = 0;
    temporary_address = get_register_pair(indirect_pair);
    access_memory_write(temporary_address, get_register(REG_A));
}

void xchg() {
    uint16_t temp_value = get_register_pair(PAIR_D);
    set_register_pair(PAIR_D, get_register_pair(PAIR_H));
    set_register_pair(PAIR_H, temp_value);
}

void rst(int number) {
    push_word(get_program_counter() + 1);
    set_program_counter((number * 8) - 1);
}

void push(Register_Pair_Enum register_pair) {
    // set_stack_access(true); // TODO ADD
    push_word(get_register_pair(register_pair));
}

void pop(Register_Pair_Enum register_pair) {
    // set_stack_access(true);
    set_register_pair(register_pair, pull_word());
}

void xthl() {
    uint16_t temporary_value = get_register_pair(PAIR_H);
    set_register_pair(PAIR_H, pull_word());
    push_word(temporary_value);
}

void sphl() {
    set_stack_pointer(get_register_pair(PAIR_H));
}

void in() {
    increment_program_counter();
    // TODO set_device_input(true);
    set_register(REG_A, read_port(access_memory_read(get_program_counter())));
}

void out() {
    increment_program_counter();
    // set_device_output(true);
    // set_write_output(true);
    write_port(access_memory_read(get_program_counter()), get_register(REG_A));
    // set_device_output(false);
    // set_write_output(false);
}

void hlt() {
    // TODO SET ACTUAL SIGNAL
    set_system_halt(true);
}
