#ifndef _CPU_CORE_H_
#define _CPU_CORE_H_

#include <stdbool.h>
#include <stdint.h>

void load_file(char *file_path, uint16_t address_offset);
void step();
void run();


#endif //_CPU_CORE_H_