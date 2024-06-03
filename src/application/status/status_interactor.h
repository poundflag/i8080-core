#ifndef _STATUS_INTERACTOR_H_
#define _STATUS_INTERACTOR_H_

#include <stdbool.h>

void set_ready_signal(bool signal);
bool is_ready_signal();

void set_wait_signal(bool signal);
bool is_wait_signal();

void set_data_bus_in(bool signal);
bool is_data_bus_in_signal();

// Active Low
void set_write_signal(bool signal);
bool is_write_signal();

void set_interrupt_enable_signal(bool signal);
bool is_interrupt_enable_signal();

void set_interrupt_request_signal(bool signal);
bool is_interrupt_request_signal();

void set_reset_signal(bool signal);
bool is_reset_signal();

void set_hold_signal(bool signal);
bool is_hold_signal();

#endif //_STATUS_INTERACTOR_H_