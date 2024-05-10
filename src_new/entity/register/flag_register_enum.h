#ifndef _FLAG_REGISTER_ENUM_H_
#define _FLAG_REGISTER_ENUM_H_

/**
 * @brief Enumeration of flag types within the flag register.
 */
typedef enum {
    CARRY = 0,     ///< Carry Flag
    PARITY = 2,    ///< Parity Flag
    AUXILIARY = 4, ///< Auxiliary Carry Flag
    ZERO = 6,      ///< Zero Flag
    SIGNED = 7     ///< Sign Flag
} Flag_Type;

#endif //_FLAG_REGISTER_ENUM_H_