#include<wh-testing/unit.h>
#include<wh-posix/pthread.h>
#include<wh-sys/atomic_lock.h>

wh_atomic_lock_s lock = { 0 };

#define STACK_SIZE 8096

void* test_thread_int_add(void* ptr) {
    wh_spinlock_v3(&lock) {
        int* value = ptr;
        *value += 10;
    }

    return nullptr;
}

i64 test_thread_simple(wh_unit_test_s* info) {
    uint8_t stack[STACK_SIZE * 10] = { 0 };
    int value = 0;

    pthread_t handle[8] = { 0 };
    pthread_attr_t attrib[8] = { 0 };

    pthread_attr_init(&attrib[0]);

    switch(pthread_create(&handle[0], &attrib[0], &test_thread_int_add, &value)) {
        default: // TODO handle errors;
           return -1;
        case 0:
            break;
    }

    pthread_join(handle[0], nullptr);
    WH_TEST_INT64EQ(info, (i64)value, 10L);

    value = 0;

    wh_for(int, i, 8) {
        printf("Spawning thread...\n");
        pthread_attr_init(&attrib[0]);
        //params.stack_base = (void*)&stack[STACK_SIZE * i];
        //params.tls_base = (void*)&tls[STACK_SIZE * i];
        //thr_new(&params, sizeof(thr_param_s));
        
        switch(pthread_create(&handle[i], &attrib[i], &test_thread_int_add, &value)) {
            default: // TODO handle errors
                goto go_cleanup;
            case 0:
                break;
        }
    }

go_cleanup:
    wh_for(int, i, 8) {
        pthread_join(handle[i], nullptr);
    }
    
    WH_TEST_INT64EQ(info, (i64)value, 80L);
    return 0;
}


i64 init(wh_unit_test_s* info) {
    WH_TEST(info, test_thread_simple(info));
    return 0;
}
