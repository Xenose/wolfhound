#include<wh-posix/unistd.h>
#include<wh-posix/errno.h>
#include<wh-posix/pthread.h>

#include<wh-sys/foreman.h>
#include<wh-sys/debug/logger.h>
#include<wh-sys/atomic_lock.h>

// The actual worker loop
void* wh_worker(void* ptr) {
    wh_worker_s* worker = ptr;

    atomic_store(&worker->thread.id, gettid());

    do {
        // Testing code
        // wh_debug(("[ %i ] Worker saying hello!"), gettid());
    } while(WH_WORKER_HALT != atomic_load(&worker->state));

    return nullptr;
}

static void _worker_create(u64 dummy, void* ptr) {
    long tid = 0;
    wh_worker_s* worker = ptr;
    //thr_param_s params = { 0 };

    pthread_attr_t attrib = { 0 };

    worker->stack.size = 1024 * 1024;
    worker->stack.ptr = wh_alloc(nullptr, worker->stack.size, &worker->stack.ptr);
    
    if (nullptr == worker->stack.ptr) {
        wh_emergency(("Failed to allocate memory"));
    }

    pthread_attr_init(&attrib);

    if (0 != pthread_attr_setstack(&attrib, worker->stack.ptr, worker->stack.size)) {
        wh_info(("Windows freeing stack and tls..."));
        wh_free(nullptr, worker->stack.ptr, &worker->stack.ptr);
    }

    atomic_store(&worker->thread.id, 0);

    switch(pthread_create(&worker->thread.handle, &attrib, &wh_worker, worker)) {
        case EAGAIN:
        case EINVAL:
        case EPERM:
            wh_emergency(("Failed to spawn worker thread"));
            // TODO handle errors
            {}
    }
}

static void _worker_destroy(u64 dummy, void* ptr) {
    wh_worker_s* worker = ptr;
    atomic_store(&worker->state, WH_WORKER_HALT);
}

static void _worker_destroy_wait(u64 dummy, void* ptr) {
    wh_worker_s* worker = ptr;
    pthread_join(worker->thread.handle, nullptr);
}

void wh_foreman_init(wh_instance_s* ins, wh_foreman_s* foreman) {
    u64 count = ins->config.foreman.worker.count;

    if (0 == count) {
        count = 4;
    } 

    wh_darray_init_std(&foreman->workers, sizeof(wh_worker_s), count);
    wh_log_debug(("Foreman reporting for duty! Worker count [ %i ]"), count);
    wh_darray_for_each(&foreman->workers, _worker_create);
}

void wh_foreman_destroy(wh_instance_s* dummy, wh_foreman_s* foreman) {
    wh_darray_for_each(&foreman->workers, _worker_destroy);
    wh_darray_for_each(&foreman->workers, _worker_destroy_wait);
}

void worker_loop(u64 index, void* data) {
}

// Idea foreman assigns work to the worker queue,
// and the pointer back tells the foreman when the
// worker was done with the work.
void wh_foreman_execute(wh_foreman_s* foreman) {
    wh_darray_for_each(&foreman->workers, worker_loop);
}
