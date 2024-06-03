#ifndef _MEMORY_ACCESS_H_
#define _MEMORY_ACCESS_H_

#include <stdint.h>

uint8_t access_memory_read(uint16_t address);
void access_memory_write(uint16_t address, uint8_t value);

#endif //_MEMORY_ACCESS_H_