#include "arithmetic_instruction.h"
#include <stdint.h>
#include <register/register_handler.h>
#include <register/flag_register_processor.h>
#include <program_counter/program_counter_handler.h>
#include "../register_pair/register_pair_interactor.h"
#include "../data_access/memory_access.h"
#include <register/flag_register_enum.h>

// TODO MOVE TO ALU

uint8_t alu_add(uint8_t value_one, uint8_t value_two, bool carry_bit) {
    set_register(REG_F, process_flag_register(value_one, value_two, carry_bit, true));
    return value_one + value_two + carry_bit;
}

uint8_t alu_sub(uint8_t value_one, uint8_t value_two, bool carry_bit) {
    set_register(REG_F, process_flag_register(value_one, value_two, carry_bit, false));
    value_two = (~value_two) & 0xFF;
    return value_one + value_two + (carry_bit ? 0 : 1);
}

uint8_t alu_and(uint8_t value_one, uint8_t value_two) {
    set_register(REG_F, process_flag_register(value_one & value_two, 0, 0, true));
    set_register_bit(REG_F, CARRY, false);
    set_register_bit(REG_F, AUXILIARY, ((value_one | value_two) & 0x08) != 0);
    return value_one & value_two;
}

uint8_t alu_or(uint8_t value_one, uint8_t value_two) {
    set_register(REG_F, process_flag_register(value_one | value_two, 0, 0, true));
    return value_one | value_two;
}

uint8_t alu_xor(uint8_t value_one, uint8_t value_two) {
    set_register(REG_F, process_flag_register(value_one ^ value_two, 0, 0, true));
    return value_one ^ value_two;
}

void add(Register_Enum source) {
    uint8_t result = alu_add(get_register(REG_A), get_register(source), false);
    set_register(REG_A, result);
}

void adi() {
    increment_program_counter();
    set_register(
        REG_A,
        alu_add(get_register(REG_A), access_memory_read(get_program_counter()), false)
    );
}

void adc(Register_Enum source) {
    uint8_t result = alu_add(get_register(REG_A), get_register(source), get_register_bit(REG_F, CARRY));
    set_register(REG_A, result);
}

void aci() {
    increment_program_counter();
    set_register(
        REG_A,
        alu_add(get_register(REG_A), access_memory_read(get_program_counter()), get_register_bit(REG_F, CARRY))
    );
}

void sub(Register_Enum source) {
    uint8_t result = alu_sub(get_register(REG_A), get_register(source), false);
    set_register(REG_A, result);
}

void sui() {
    increment_program_counter();
    set_register(
        REG_A,
        alu_sub(get_register(REG_A), access_memory_read(get_program_counter()), false)
    );
}

void sbb(Register_Enum source) {
    uint8_t result = alu_sub(get_register(REG_A), get_register(source), get_register_bit(REG_F, CARRY));
    set_register(REG_A, result);
}

void sbi() {
    increment_program_counter();
    set_register(
        REG_A,
        alu_sub(get_register(REG_A), access_memory_read(get_program_counter()), get_register_bit(REG_F, CARRY))
    );
}

void inr(Register_Enum destination) {
    bool carry = get_register_bit(REG_F, CARRY);
    uint8_t result = alu_add(get_register(destination), 1, false);
    set_register(destination, result);
    set_register_bit(REG_F, CARRY, carry);
}

void dcr(Register_Enum destination) {
    bool carry = get_register_bit(REG_F, CARRY);
    uint8_t result = alu_sub(get_register(destination), 1, false);
    set_register(destination, result);
    set_register_bit(REG_F, CARRY, carry);
}

void inx(Register_Pair_Enum destination) {
    set_register_pair(destination, get_register_pair(destination) + 1);
}

void dcx(Register_Pair_Enum destination) {
    set_register_pair(destination, get_register_pair(destination) - 1);
}

void dad(Register_Pair_Enum source) {
    uint16_t h_value = get_register_pair(PAIR_H);
    bool carry = (h_value + get_register_pair(source)) > 0xFFFF;
    set_register_pair(PAIR_H, h_value + get_register_pair(source));
    set_register_bit(REG_F, CARRY, carry);
}

void daa() {
    // Stolen from
    // https://github.com/GunshipPenguin/lib8080/blob/master/src/i8080.c
    // Line: 405 | I don't really know, what this mess does
    uint8_t add1 = 0;

    if (((get_register(REG_A) & 0xF) > 9) || get_register_bit(REG_F, AUXILIARY)) {
        add1 |= 0x06;
    }

    int carry = get_register_bit(REG_F, CARRY);
    /*
     * If the upper nibble is greater than 9
     * or the upper nibble will be greater than 9 when adding 6 to the lower
     * nibble or the carry flag is set
     */
    if (((get_register(REG_A) & 0xF0) > 0x90) || (((get_register(REG_A) & 0xF0) >= 0x90) && ((get_register(REG_A) & 0xF) > 9)) ||
        get_register_bit(REG_F, CARRY)) {
        add1 |= 0x60;
        carry = 1;
    }

    set_register(REG_A, alu_add(get_register(REG_A), add1, false));

    // The carry bit is unaffected if there is no carry out of the upper nibble
    set_register_bit(REG_F, CARRY, carry);
}

void ana(Register_Enum source) {
    set_register(REG_A, alu_and(get_register(REG_A), get_register(source)));
}

void ani() {
    increment_program_counter();
    set_register(REG_A, alu_and(get_register(REG_A), access_memory_read(get_program_counter())));
}

void ora(Register_Enum source) {
    set_register(REG_A, alu_or(get_register(REG_A), get_register(source)));
}

void ori() {
    increment_program_counter();
    set_register(REG_A, alu_or(get_register(REG_A), access_memory_read(get_program_counter())));
}

void xra(Register_Enum source) {
    set_register(REG_A, alu_xor(get_register(REG_A), get_register(source)));
}

void xri() {
    increment_program_counter();
    set_register(REG_A, alu_xor(get_register(REG_A), access_memory_read(get_program_counter())));
}

void cmp(Register_Enum source) { // TODO CHECK WHAT TO DO
    alu_sub(get_register(REG_A), get_register(source), false);
}

void cpi() {
    increment_program_counter();
    alu_sub(get_register(REG_A), access_memory_read(get_program_counter()), false);
}

void rlc() {
    uint8_t a_value = get_register(REG_A);
    bool last_bit_of_value = (a_value >> 7) & 1;
    set_register(REG_A, (a_value << 1 | last_bit_of_value) & 0xFF);
    set_register_bit(REG_F, CARRY, (a_value & 0x80) == 0x80);
}

void rrc() {
    uint8_t a_value = get_register(REG_A);
    uint8_t first_bit_of_value = (a_value << 7) & 0x80;
    set_register(REG_A, (a_value >> 1 | first_bit_of_value) & 0xFF);
    set_register_bit(REG_F, CARRY, (a_value & 1) == 1);
}

void ral() {
    uint8_t a_value = get_register(REG_A);
    bool carry_value = get_register_bit(REG_F, CARRY);
    set_register(REG_A, (a_value << 1 | carry_value) & 0xFF);
    set_register_bit(REG_F, CARRY, (a_value & 0x80) == 0x80);
}

void rar() {
    uint8_t a_value = get_register(REG_A);
    uint8_t carry_value = (get_register_bit(REG_F, CARRY) << 7) & 0x80;
    set_register(REG_A, (a_value >> 1 | carry_value) & 0xFF);
    set_register_bit(REG_F, CARRY, (a_value & 1) == 1);
}

void cma() {
    set_register(REG_A, ~get_register(REG_A));
}

void cmc() {
    set_register_bit(REG_F, CARRY, !get_register_bit(REG_F, CARRY));
}

void stc() {
    set_register_bit(REG_F, CARRY, true);
}
