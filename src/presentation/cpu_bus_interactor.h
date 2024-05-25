/**
 * @file cpu_bus_interactor.h
 * @brief The main interface to get data like the state of the cpu or the data and address bus.
 */
#ifndef _BUS_CONTROLLER_H_
#define _BUS_CONTROLLER_H_

#include <stdint.h>

/**
 * @return The current data that's placed on the address bus.
 */
uint16_t get_address_bus();

/**
 * @return The current data that's placed on the data bus.
 */
uint8_t get_data_bus();

#endif //_BUS_CONTROLLER_H_
