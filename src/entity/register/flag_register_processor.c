#include "flag_register_processor.h"

static const bool parity_table[256] = {1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1,
                                      0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0,
                                      0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0,
                                      1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1,
                                      0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1,
                                      0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1,
                                      1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1};

bool is_result_zero(uint8_t result) { return result == 0; }

bool is_result_signed(uint8_t result) { return (result & 0x80) == 0x80; }

bool is_result_parity(uint8_t result) { return parity_table[result & 0xFF]; }

bool is_result_carry(uint16_t result) { return (result & 0x100) == 0x100; }

bool is_result_auxiliary_carry(uint8_t value_one, uint8_t value_two, bool carry_bit) {
    return ((value_one & 0xF) + (value_two & 0xF) + carry_bit) & 0x10;
}

uint8_t process_flag_register(uint8_t value_one, uint8_t value_two, bool carry_flag, bool is_addtion_operation) {
    uint16_t result = 0;
    if (is_addtion_operation) {
        result = value_one + value_two + carry_flag;
    } else {
        value_two = (~value_two) & 0xFF;
        carry_flag = !carry_flag;
        result = value_one + value_two + carry_flag;
    }

    bool carry_bit = is_result_carry(result);
    bool parity_bit = is_result_parity(result & 0xFF);
    bool auxiliary_bit = is_result_auxiliary_carry(value_one, value_two, carry_flag);
    bool zero_bit = is_result_zero(result & 0xFF);
    bool signed_bit = is_result_signed(result & 0xFF);

    if (!is_addtion_operation) {
        carry_bit = !carry_bit;
    }

    return carry_bit | 2 | (parity_bit << 2) | (auxiliary_bit << 4) | (zero_bit << 6) | (signed_bit << 7);
}
