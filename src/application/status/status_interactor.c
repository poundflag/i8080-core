#include "status_interactor.h"

bool ready_signal = true;
bool wait_signal = false;
bool data_bus_in_signal = true;
bool write_signal = false;
bool interrupt_enable_signal = false;
bool interrupt_request_signal = false;
bool reset_signal = false;
bool hold_signal = false;

void set_ready_signal(bool signal) {
    ready_signal = signal;
}

bool is_ready_signal() {
    return ready_signal;
}

void set_wait_signal(bool signal) {
    wait_signal = signal;
}

bool is_wait_signal() {
    return wait_signal;
}

void set_data_bus_in(bool signal) {
    data_bus_in_signal = signal;
}

bool is_data_bus_in_signal() {
    return data_bus_in_signal;
}

void set_write_signal(bool signal) {
    write_signal = signal;
}

bool is_write_signal() {
    return !write_signal;
}

void set_interrupt_enable_signal(bool signal) {
    interrupt_enable_signal = signal;
}

bool is_interrupt_enable_signal() {
    return interrupt_enable_signal;
}

void set_interrupt_request_signal(bool signal) {
    interrupt_request_signal = signal;
}

bool is_interrupt_request_signal() {
    return interrupt_request_signal;
}

void set_reset_signal(bool signal) {
    reset_signal = signal;
}

bool is_reset_signal() {
    return reset_signal;
}

void set_hold_signal(bool signal) {
    hold_signal = signal;
}

bool is_hold_signal() {
    return hold_signal;
}
