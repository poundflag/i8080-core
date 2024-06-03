#include "register_handler.h"

uint8_t register_array[REG_ENUM_SIZE] = {[REG_F] = 0b00000010};

uint8_t read_register(Register_Enum source) {
    return register_array[source];
}

void write_register(Register_Enum destination, uint8_t value) {
    // TODO ADD CHECK
    register_array[destination] = value;
}

bool get_register_bit(Register_Enum register_source, int bit_index) {
    return (read_register(register_source) >> bit_index) & 1;
}

void set_register_bit(Register_Enum register_destination, int bit_index, bool state) {
    uint8_t temporary_register_value = read_register(register_destination);
    if (state) {
        temporary_register_value |= (1 << bit_index);
    } else {
        temporary_register_value &= ~(1 << bit_index);
    }
    write_register(register_destination, temporary_register_value);
}