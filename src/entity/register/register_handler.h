#ifndef _REGISTER_HANDLER_H_
#define _REGISTER_HANDLER_H_

#include <stdint.h>
#include <stdbool.h>
#include "register_enum.h"

uint8_t read_register(Register_Enum source);

void write_register(Register_Enum destination, uint8_t value);

/**
 * @brief Gets the state of a specific bit within a register.
 *
 * @param[in] register_source The register to check.
 * @param[in] bit_index The index of the bit to check.
 * @return The state of the specified bit.
 */
bool get_register_bit(Register_Enum register_source, int bit_index);

/**
 * @brief Sets the state of a specific bit within a register.
 *
 * @param[in] register_destination The register to modify.
 * @param[in] bit_index The index of the bit to modify.
 * @param[in] state The desired state for the bit.
 */
void set_register_bit(Register_Enum register_destination, int bit_index, bool state);

#endif //_REGISTER_HANDLER_H_