#include "../../../unity/src/unity.h"
#include "../../../src_new/entity/program_counter/program_counter_handler.c"

void setUp() {
    set_program_counter(0);
}

void test_get_a_program_counter_and_have_the_default_value() { TEST_ASSERT_EQUAL_INT(0, get_program_counter()); }

void test_set_the_program_counter() {
    set_program_counter(10);
    TEST_ASSERT_EQUAL_INT(10, get_program_counter());
}

void test_increment_the_program_counter() {
    increment_program_counter();
    TEST_ASSERT_EQUAL_INT(1, get_program_counter());
}
