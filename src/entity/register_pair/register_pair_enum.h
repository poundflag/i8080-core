#ifndef _REGISTER_PAIR_ENUM_H_
#define _REGISTER_PAIR_ENUM_H_

/**
 * @brief Enumeration of register pairs.
 */
typedef enum {
    PAIR_PSW,       ///< Program Status Word Register Pair
    PAIR_B,         ///< BC Register Pair
    PAIR_D,         ///< DE Register Pair
    PAIR_H,         ///< HL Register Pair
    PAIR_ENUM_SIZE, ///< Size of the Register_Pair enum
    PAIR_SP         ///< Stack Pointer Register Pair. Is outside of PAIR_ENUM_SIZE to avoid being looped.
} Register_Pair_Enum;

#endif //_REGISTER_PAIR_ENUM_H_