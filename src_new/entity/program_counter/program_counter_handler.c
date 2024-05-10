#include "program_counter_handler.h"

uint16_t program_counter = 0;

uint16_t get_program_counter() { return program_counter; }

void set_program_counter(uint16_t value) { program_counter = value; }

void increment_program_counter() { program_counter++; }