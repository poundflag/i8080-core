#ifndef _CPU_STATUS_RESPONSE_H_
#define _CPU_STATUS_RESPONSE_H_

#include <stdbool.h>

struct CpuStatusResponse {
    bool stack_access;
    bool memory_read;
    bool first_machine_cycle;
    bool write_output;
    bool device_output;
    bool device_input;
};

#endif //_CPU_STATUS_RESPONSE_H_