#include <unity.h>
#include <memory/memory_repository.h>

void test_should_write_to_memory() {
    write_to_memory(0x22, 123);
    TEST_ASSERT_EQUAL(123, read_from_memory(0x22));
}

void test_read_from_memory() {
    write_to_memory(0x10, 0x22);
    TEST_ASSERT_EQUAL(0x22, read_from_memory(0x10));
}