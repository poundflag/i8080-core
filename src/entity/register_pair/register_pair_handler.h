#ifndef _REGISTER_PAIR_HANDLER_H_
#define _REGISTER_PAIR_HANDLER_H_

#include <stdint.h>
#include "register_pair_enum.h"

uint16_t read_register_pair(Register_Pair_Enum source);

void write_register_pair(Register_Pair_Enum source, uint16_t value);

#endif //_REGISTER_PAIR_HANDLER_H_