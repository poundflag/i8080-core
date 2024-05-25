/**
 * @file flag_register_processor.h
 * @brief Functions to process and check flags within the flag register.
 */
#ifndef _FLAG_REGISTER_PROCESSOR_H_
#define _FLAG_REGISTER_PROCESSOR_H_

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Gets the result of the flag register based on the operation and inputs.
 *
 * This function gets the result of the flag register based on the provided values and operation. It doesn't set the flag register.
 *
 * @param[in] value_one The first value involved in the operation.
 * @param[in] value_two The second value involved in the operation.
 * @param[in] carry_flag The carry flag from a previous operation.
 * @param[in] is_addition_operation Boolean value if the current operation is an addition.
 *  If false it gets treated as an subtraction operation
 * @return The value of the flag register after processing.
 */
uint8_t process_flag_register(uint8_t value_one, uint8_t value_two, bool carry_flag, bool is_addtion_operation);

#endif //_FLAG_REGISTER_PROCESSOR_H_
