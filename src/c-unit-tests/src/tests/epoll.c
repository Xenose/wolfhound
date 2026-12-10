#include<wh-testing/unit.h>
#include<wh-sys/data/list.h>
#include<wh-sys/debug/logger.h>
#include<wh-posix/fcntl.h>
#include<wh-posix/time.h>

#include<wh-posix/sys/epoll.h>
#include<wh-posix/pthread.h>
#include<wh-sys/socket.h>

#define MAX_EVENTS 10

typedef struct {
    wh_socket_s client;
    wh_socket_s server;

    epoll_event_t events[MAX_EVENTS];

    wh_unit_test_s* info;

    struct {
        int fd;
    } epoll;
} _ctx;


i64 simple_recv(wh_unit_test_s* info, _ctx* ctx) {
    char buffer[256] = { 0 };
    int incoming = 0;
    int nfds = epoll_wait(ctx->epoll.fd, ctx->events, MAX_EVENTS, 0);
   
    if (ctx->server.fd == ctx->events[0].data.fd) {
        incoming = accept(ctx->events[0].data.fd, nullptr, 0);

        if (-1 == incoming) {
            WH_TEST_FAIL(info);
        }

        WH_TEST_STREQ(info, "Hello, World!", buffer);
    } else {
        WH_TEST_FAIL(info);
    }


    return 0;
}

void* thread_simple_recv(void* ptr) {
    _ctx* ctx = ptr;

    WH_TEST(ctx->info, simple_recv(ctx->info, ctx));

    return nullptr;
}

i64 init(wh_unit_test_s* info) {
    // Debug code
    wh_log_set_level(WH_LOG_LEVEL_ALL, 1);

    // Start of test
    _ctx ctx = { 0 };
    pthread_t handle = { 0 };
    epoll_event_t se; // Server Event
    
    ctx.info = info;
    ctx.epoll.fd = epoll_create1(0);

    if (-1 == ctx.epoll.fd) {
        WH_TEST_FAIL(info);
        goto go_error_exit;
    }
    
    ctx.server = wh_socket_init("[::1]", "8080", WH_SOCKET_TCP, WH_SOCKET_SERVER);

    if (-1 == ctx.server.fd) {
        WH_TEST_FAIL(info);
        wh_log_error(("Failed to allocate server FD!\n"));
        goto go_error_exit;
    }
    
    se.events = EPOLLIN;
    se.data.fd = ctx.server.fd;

    if (-1 == epoll_ctl(ctx.epoll.fd, EPOLL_CTL_ADD, ctx.server.fd, &se)) {
    }

    ctx.client = wh_socket_init("[::1]", "8080", WH_SOCKET_TCP, WH_SOCKET_CLIENT);

    if (-1 == ctx.client.fd) {
        WH_TEST_FAIL(info);
        wh_log_error(("Failed to allocate client FD!\n"));
        goto go_error_exit;
    }
    
    switch(pthread_create(&handle, nullptr, &thread_simple_recv, &ctx)) {
    }

    sendto(ctx.client.fd, "Hello, World!", 13, 0, nullptr, 0);
    pthread_join(handle, nullptr);
go_error_exit:
    return 0;
}
