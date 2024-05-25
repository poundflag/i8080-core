#ifndef _PROGRAM_COUNTER_HANDLER_H_
#define _PROGRAM_COUNTER_HANDLER_H_

#include <stdint.h>

uint16_t get_program_counter();

void set_program_counter(uint16_t value);

void increment_program_counter();

#endif //_PROGRAM_COUNTER_HANDLER_H_