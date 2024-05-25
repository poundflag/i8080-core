/**
 * @file arithmetic_instruction.h
 * @brief Defines various arithmetic instructions.
 */
#ifndef _ARITHMETIC_INSTRUCTION_H_
#define _ARITHMETIC_INSTRUCTION_H_

#include <register/register_enum.h>
#include <register_pair/register_pair_enum.h>
#include <stdbool.h>

/**
 * @brief Adds the value of a specified register to the accumulator (A).
 *
 * @details
 * Opcode: `10000SSS`
 * Flags Affected: Z, S, P, C, A
 *
 * @param[in] source The source register to be added to A.
 */
void add(Register_Enum source);

/**
 * @brief Adds an immediate value to the accumulator (A) with carry.
 *
 * @details
 * Opcode: `11000110 db`
 * Flags Affected: Z, S, P, C, A
 *
 */
void adi();

/**
 * @brief Adds the value of a specified register to A with carry.
 *
 * @details
 * Opcode: `10001SSS`
 * Flags Affected: Z, S, P, C, A
 *
 * @param[in] source The source register to be added to A.
 */
void adc(Register_Enum source);

/**
 * @brief Adds an immediate value to A with carry.
 *
 * @details
 * Opcode: `11001110 db`
 * Flags Affected: Z, S, P, C, A
 *
 */
void aci();

/**
 * @brief Subtracts the value of a specified register from the accumulator (A).
 *
 * @details
 * Opcode: `10010SSS`
 * Flags Affected: Z, S, P, C, A
 *
 * @param[in] source The source register to be subtracted from A.
 */
void sub(Register_Enum source);

/**
 * @brief Subtracts an immediate value from the accumulator (A).
 *
 * @details
 * Opcode: `11010110 db`
 * Flags Affected: Z, S, P, C, A
 *
 */
void sui();

/**
 * @brief Subtracts the value of a specified register from A with borrow.
 *
 * @details
 * Opcode: `10011SSS`
 * Flags Affected: Z, S, P, C, A
 *
 * @param[in] source The source register to be subtracted from A.
 */
void sbb(Register_Enum source);

/**
 * @brief Subtracts an immediate value from A with borrow.
 *
 * @details
 * Opcode: `11011110 db`
 * Flags Affected: Z, S, P, C, A
 *
 */
void sbi();

/**
 * @brief Increments the specified register.
 *
 * @details
 * Opcode: `00DDD100`
 * Flags Affected: Z, S, P, A
 *
 * @param[in] destination The register to be incremented.
 */
void inr(Register_Enum destination);

/**
 * @brief Decrements the specified register.
 *
 * @details
 * Opcode: `00DDD101`
 * Flags Affected: Z, S, P, A
 *
 * @param[in] destination The register to be decremented.
 */
void dcr(Register_Enum destination);

/**
 * @brief Increments the specified register pair.
 *
 * @details
 * Opcode: `00RP0011`
 *
 * @param[in] destination The register pair to be incremented.
 */
void inx(Register_Pair_Enum destination);

/**
 * @brief Decrements the specified register pair.
 *
 * @details
 * Opcode: `00RP1011`
 *
 * @param[in] destination The register pair to be decremented.
 */
void dcx(Register_Pair_Enum destination);

/**
 * @brief Adds the value of the specified register pair to HL (16-bit addition).
 *
 * @details
 * Opcode: `00RP1001`
 * Flags Affected: C
 *
 * @param[in] source The source register pair to be added to HL.
 */
void dad(Register_Pair_Enum source);

/**
 * @brief Performs decimal adjust on the accumulator (A) after addition.
 *
 * @details
 * Opcode: `00100111`
 * Flags Affected: Z, S, P, C, A
 *
 */
void daa();

/**
 * @brief Performs bitwise AND between the accumulator (A) and the specified register.
 *
 * @details
 * Opcode: `10100SSS`
 * Flags Affected: Z, S, P, C
 *
 * @param[in] source The source register to be ANDed with A.
 */
void ana(Register_Enum source);

/**
 * @brief Performs bitwise AND between the accumulator (A) and an immediate value.
 *
 * @details
 * Opcode: `11100110 db`
 * Flags Affected: Z, S, P, C
 *
 */
void ani();

/**
 * @brief Performs bitwise OR between the accumulator (A) and the specified register.
 *
 * @details
 * Opcode: `10110SSS`
 * Flags Affected: Z, S, P, C
 *
 * @param[in] source The source register to be ORed with A.
 */
void ora(Register_Enum source);

/**
 * @brief Performs bitwise OR between the accumulator (A) and an immediate value.
 *
 * @details
 * Opcode: `11110110`
 * Flags Affected: Z, S, P, C
 *
 */
void ori();

/**
 * @brief Performs exclusive OR between the accumulator (A) and the specified register.
 *
 * @details
 * Opcode: `10101SSS`
 * Flags Affected: Z, S, P, C
 *
 * @param[in] source The source register to be XORed with A.
 */
void xra(Register_Enum source);

/**
 * @brief Performs exclusive OR between the accumulator (A) and an immediate value.
 *
 * @details
 * Opcode: `11101110 db`
 * Flags Affected: Z, S, P, C
 *
 */
void xri();

/**
 * @brief Compares the accumulator (A) with the specified register.
 *
 * @details
 * Opcode: `10111SSS`
 * Flags Affected: Z, S, P, C, A
 *
 * @param[in] source The source register to be compared with A.
 */
void cmp(Register_Enum source);

/**
 * @brief Compares the accumulator (A) with an immediate value.
 *
 * @details
 * Opcode: `11111110`
 * Flags Affected: Z, S, P, C, A
 */
void cpi();

/**
 * @brief Rotates the accumulator (A) left through carry.
 *
 * @details
 * Opcode: `00000111`
 * Flags Affected: C
 *
 */
void rlc();

/**
 * @brief Rotates the accumulator (A) right through carry.
 *
 * @details
 * Opcode: `00001111`
 * Flags Affected: C
 *
 */
void rrc();

/**
 * @brief Rotates the accumulator (A) left through carry.
 *
 * @details
 * Opcode: `00010111`
 * Flags Affected: C
 *
 */
void ral();

/**
 * @brief Rotates the accumulator (A) right through carry.
 *
 * @details
 * Opcode: `00011111`
 * Flags Affected: C
 *
 */
void rar();

/**
 * @brief Complements the accumulator (A).
 *
 * @details
 * Opcode: `00101111`
 *
 */
void cma();

/**
 * @brief Complements the carry flag.
 *
 * @details
 * Opcode: `00111111`
 * Flags Affected: C
 *
 */
void cmc();

/**
 * @brief Sets the carry flag.
 *
 * @details
 * Opcode: `00110111`
 * Flags Affected: C
 */
void stc();

#endif //_ARITHMETIC_INSTRUCTION_H_
