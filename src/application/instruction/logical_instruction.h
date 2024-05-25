/**
 * @file logical_instruction.h
 * @brief Defines various logical instructions.
 */
#ifndef _LOGICAL_INSTRUCTION_H_
#define _LOGICAL_INSTRUCTION_H_

#include <register/register_enum.h>
#include <register_pair/register_pair_enum.h>
#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Moves the value of the source register into the destination register.
 *
 * @details
 * Opcode: `01DDDSSS`
 *
 * @param[in] destination The destination register.
 * @param[in] source The source register.
 */
void mov(Register_Enum destination, Register_Enum source);

/**
 * @brief Moves an immediate value into the specified register.
 *
 * @details
 * Opcode: `00DDD110 db`
 *
 * @param[in] destination The destination register.
 */
void mvi(Register_Enum destination);

/**
 * @brief Loads an immediate value into the specified register pair.
 *
 * @details
 * Opcode: `00RP0001 lb hb`
 *
 * @param[in] destination The destination register pair.
 */
void lxi(Register_Pair_Enum destination);

/**
 * @brief Loads the value from memory address into the accumulator (A).
 *
 * @details
 * Opcode: `00111010 lb hb`
 *
 */
void lda();

/**
 * @brief Stores the value of the accumulator (A) into a memory address.
 *
 * @details
 * Opcode: `00110010 lb hb`
 *
 */
void sta();

/**
 * @brief Loads H:L from a memory address.
 *
 * @details
 * Opcode: `00101010 lb hb`
 *
 */
void lhld();

/**
 * @brief Stores H:L to a memory address.
 *
 * @details
 * Opcode: `00100010 lb hb`
 *
 */
void shld();

/**
 * @brief Loads a value from memory addressed by register pair into the accumulator (A).
 *
 * @details
 * Opcode: `00RP1010 *1`
 *
 * @param[in] indirect_pair The indirect register pair (BC or DE).
 */
void ldax(Register_Pair_Enum indirect_pair);

/**
 * @brief Stores the value of the accumulator (A) into memory addressed by register pair.
 *
 * @details
 * Opcode: `00RP0010 *1`
 *
 * @param[in] indirect_pair The indirect register pair (BC or DE).
 */
void stax(Register_Pair_Enum indirect_pair);

/**
 * @brief Exchanges the contents of DE and HL registers.
 *
 * @details
 * Opcode: `11101011`
 *
 */
void xchg();

/**
 * @brief Restarts the CPU by performing a subroutine call to the specified address.
 *
 * @details
 * Opcode: `11NNN111`
 *
 * @param[in] number The restart number (n) multiplied by 8.
 */
void rst(int number);

/**
 * @brief Pushes the contents of the specified register pair onto the stack.
 *
 * @details
 * Opcode: `11RP0101 *2`
 *
 * @param[in] register_pair The register pair to push.
 */
void push(Register_Pair_Enum register_pair);

/**
 * @brief Pops the contents from the stack into the specified register pair.
 *
 * @details
 * Opcode: `11RP0001 *2`
 *
 * @param[in] register_pair The register pair to pop into.
 */
void pop(Register_Pair_Enum register_pair);

/**
 * @brief Swaps the contents of H:L register pair with the top word on the stack.
 *
 * @details
 * Opcode: `11100011`
 *
 */
void xthl();

/**
 * @brief Sets the stack pointer (SP) to the contents of H:L register pair.
 *
 * @details
 * Opcode: `11111001`
 *
 */
void sphl();

/**
 * @brief Reads input data from a specified port into the accumulator (A).
 *
 * @details
 * Opcode: `11011011 pa`
 *
 */
void in();

/**
 * @brief Writes the contents of the accumulator (A) to a specified port.
 *
 * @details
 * Opcode: `11010011 pa`
 *
 */
void out();

/**
 * @brief Halts the processor, stopping further execution.
 *
 * @details
 * Opcode: `01110110`
 *
 */
void hlt();

#endif //_LOGICAL_INSTRUCTION_H_