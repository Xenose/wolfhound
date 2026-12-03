#include<wh-testing/unit.h>
#include<wh-posix/thr.h>
#include<wh-sys/atomic_lock.h>

wh_atomic_lock_s lock = { 0 };

#define STACK_SIZE 8096

void test_thread_int_add(void* ptr) {
    wh_spinlock_v3(&lock) {
        int* value = ptr;
        *value += 10;
    }
}

i64 test_thread_simple(wh_unit_test_s* info) {
    uint8_t stack[STACK_SIZE * 10] = { 0 };
    uint8_t tls[STACK_SIZE * 10] = { 0 };

    int value = 0;
    long tid = 0;

    thr_param_s params = (thr_param_s) {
        &test_thread_int_add, &value, 
        (void*)stack, STACK_SIZE,
        (void*)tls, STACK_SIZE, 
        &tid
    };

    thr_new(&params, sizeof(thr_param_s));
    thr_wait(tid);

    WH_TEST_INT64EQ(info, (i64)value, 10L);

    value = 0;

    wh_for(int, i, 8) {
        printf("Spawning thread...\n");
        params.stack_base = (void*)&stack[STACK_SIZE * i];
        params.tls_base = (void*)&tls[STACK_SIZE * i];

        thr_new(&params, sizeof(thr_param_s));
    }
    
    sleep(1);
    WH_TEST_INT64EQ(info, (i64)value, 80L);

    return 0;
}


i64 init(wh_unit_test_s* info) {
    WH_TEST(info, test_thread_simple(info));
    return 0;
}
