#include "cpu_core.h"
#include <file/file_repository.h>
#include <memory/memory_repository.h>
#include "program_counter/program_counter_handler.h"
#include <instruction/instruction_interactor.h>
#include <data_access/memory_access.h>
#include <status/status_interactor.h>

void load_file(char *file_path, uint16_t address_offset) {
    File_Response file_response = read_binary_from_file(file_path);
    if (file_response.file_data != NULL && file_response.file_size != -1) {
        load_memory(file_response.file_data, file_response.file_size, address_offset);
        free(file_response.file_data);
    }
}

void step() {
    uint8_t opcode = access_memory_read(get_program_counter());
    decode_execute_instruction(opcode);
    increment_program_counter();
}

void run() {
    while (is_hold_signal()) {
        step();
    }
}