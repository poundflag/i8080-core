#ifndef _REGISTER_ENUM_H_
#define _REGISTER_ENUM_H_

/**
 * @brief Enumeration of general-purpose registers and the flag register.
 */
typedef enum {
    REG_A,         ///< Accumulator Register A
    REG_B,         ///< General-purpose Register B
    REG_C,         ///< General-purpose Register C
    REG_D,         ///< General-purpose Register D
    REG_E,         ///< General-purpose Register E
    REG_H,         ///< General-purpose Register H
    REG_L,         ///< General-purpose Register L
    REG_F,         ///< Flags Register F
    REG_ENUM_SIZE, ///< Size of the Register enum
    REG_M          ///< Memory-Mapped Register M. Is outside of REG_ENUM_SIZE to avoid being looped.
} Register_Enum;

#endif //_REGISTER_ENUM_H_