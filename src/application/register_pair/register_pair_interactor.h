#ifndef _REGISTER_PAIR_INTERACTOR_H_
#define _REGISTER_PAIR_INTERACTOR_H_

#include <stdint.h>
#include <register_pair/register_pair_enum.h>

uint16_t get_register_pair(Register_Pair_Enum source);

void set_register_pair(Register_Pair_Enum source, uint16_t value);

#endif //_REGISTER_PAIR_INTERACTOR_H_