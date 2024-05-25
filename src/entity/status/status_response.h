#ifndef _STATUS_RESPONSE_H_
#define _STATUS_RESPONSE_H_

#include <stdbool.h>

struct StatusResponse {
    bool ready;
    bool wait;
    bool data_bus_in;
    bool write;
    // bool sync;
    // bool hold_acknowledge;
    bool interrupt_enable;
    bool interrupt_request;
    bool reset;
};

#endif //_STATUS_RESPONSE_H_