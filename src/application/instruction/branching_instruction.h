/**
 * @file branching_instruction.h
 * @brief Defines branching instructions.
 */
#ifndef _BRANCHING_INSTRUCTION_H_
#define _BRANCHING_INSTRUCTION_H_

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Defines different conditions for branching instructions.
 */
typedef enum {
    COND_CARRY,       ///< Carry flag is set
    COND_NO_CARRY,    ///< Carry flag is not set
    COND_MINUS,       ///< Negative (MSB of A is 1)
    COND_POSITIVE,    ///< Positive or zero (MSB of A is 0)
    COND_PARITY_EVEN, ///< Parity flag is even
    COND_PARITY_ODD,  ///< Parity flag is odd
    COND_ZERO,        ///< Zero flag is set
    COND_NOT_ZERO     ///< Zero flag is not set
} Condition;

/**
 * @brief Unconditionally jumps to the specified address.
 *
 * @details
 * Opcode: `11000011 lb hb`
 *
 */
void jmp();

/**
 * @brief Conditionally jumps to the specified address based on the condition.
 *
 * @details
 * Opcode: `11CCC010 lb hb`
 *
 * @param[in] condition The condition for the jump.
 */
void jmp_conditional(Condition condition);

/**
 * @brief Unconditionally calls a subroutine at the specified address.
 *
 * @details
 * Opcode: `11001101 lb hb`
 *
 */
void call();

/**
 * @brief Conditionally calls a subroutine at the specified address based on the condition.
 *
 * @details
 * Opcode: `11CCC100 lb hb`
 *
 * @param[in] condition The condition for the call.
 */
void call_conditional(Condition condition);

/**
 * @brief Unconditionally returns from a subroutine.
 *
 * @details
 * Opcode: `11001001`
 *
 */
void ret();

/**
 * @brief Conditionally returns from a subroutine based on the condition.
 *
 * @details
 * Opcode: `11CCC000`
 *
 * @param[in] condition The condition for the return.
 */
void ret_conditional(Condition condition);

/**
 * @brief Jumps to the address specified in the H:L register pair.
 *
 * @details
 * Opcode: `11101001`
 *
 */
void pchl();

#endif //_BRANCHING_INSTRUCTION_H_
