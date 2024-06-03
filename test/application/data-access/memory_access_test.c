#include <unity.h>
#include <data_access/memory_access.h>
#include <status/status_interactor.h>

void test_access_memory_read() {
    // When
    access_memory_read(0x10);
    
    // Then
    TEST_ASSERT_TRUE(is_data_bus_in_signal());
    TEST_ASSERT_TRUE(is_ready_signal());
    TEST_ASSERT_TRUE(is_write_signal());
    TEST_ASSERT_FALSE(is_wait_signal());
}

void test_access_memory_write() {
    // When
    access_memory_write(0x10, 1);
    
    // Then
    TEST_ASSERT_FALSE(is_data_bus_in_signal());
    TEST_ASSERT_TRUE(is_ready_signal());
    TEST_ASSERT_FALSE(is_write_signal());
    TEST_ASSERT_FALSE(is_wait_signal());
}