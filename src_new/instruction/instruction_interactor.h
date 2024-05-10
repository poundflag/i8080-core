/**
 * @file instruction_interactor.h
 * @brief Defines functions for decoding and executing instructions.
 */
#ifndef _INSTRUCTION_H_
#define _INSTRUCTION_H_

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Decodes and executes the instruction based on the opcode.
 *
 * @details This function takes the opcode and performs the corresponding instruction execution.
 * It wont run the entire instruction but just the one machine cycle.
 *
 * @param[in] opcode The opcode of the instruction.
 * @param[in] machine_cycle The current machine cycle.
 * @return True if the operation was successful, otherwise false.
 */
bool decode_execute_instruction(uint8_t opcode, int machine_cycle);

#endif //_INSTRUCTION_H_
