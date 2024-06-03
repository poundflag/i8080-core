#ifndef _REGISTER_INTERACTOR_H_
#define _REGISTER_INTERACTOR_H_

#include <register/register_enum.h>
#include <stdint.h>

uint8_t get_register(Register_Enum source);

void set_register(Register_Enum destination, uint8_t value);

#endif //_REGISTER_INTERACTOR_H_