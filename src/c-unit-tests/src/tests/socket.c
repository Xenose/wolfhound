#include<wh-testing/unit.h>
#include<wh-sys/debug/logger.h>
#include<wh-sys/socket.h>
#include<wh-posix/pthread.h>
#include<wh-posix/stdatomic.h>
#include<wh-posix/errno.h>

typedef struct {
    ai8 done;

    wh_socket_s* server;
    wh_socket_s* client;

    wh_buffer_s msg;
} _context;

void* send_request(void* ptr) {
    int result = 0;
    _context* ctx = ptr;

    wh_for (int, i, 100) {
        result = sendto(ctx->client->fd, ctx->msg.ptr, ctx->msg.bytes, 0, nullptr, 0);

        if (-1 == result) {
            wh_info(("Failed to send [ $n ]"), errno);
        }
        
        if (atomic_load(&ctx->done)) {
            break;
        }
    }

    atomic_store(&ctx->done, 1);
    return nullptr;
}

i64 single_requst(wh_unit_test_s* info, u64 type, char* port) {
    pthread_t handle;
    int cfd = 0; // client fd

    wh_socket_s server = { 0 };
    wh_socket_s client = { 0 };

    _context ctx = { 0 };

    size_t bytes = 0;
    wh_buffer_s buffer = {
        (u8[1024]){0},
        1023
    };

    wh_buffer_s msg = {
        "Hello, World!",
        13
    };

    server = wh_socket_init("::", port, type, WH_SOCKET_SERVER);
    client = wh_socket_init("::1", port, type, WH_SOCKET_CLIENT);

    if (-1 == server.fd || -1 == client.fd) {
        wh_log_error(("Failed to create sockets [ server : %i ], [ client : %i ]"),
                server.fd, client.fd);
        WH_TEST_FAIL(info);
        return -1;
    }

    ctx.server = &server;
    ctx.client = &client;
    ctx.msg = msg;

    switch(pthread_create(&handle, nullptr, &send_request, &ctx)) {
        case EAGAIN:
        case EINVAL:
        case EPERM:
            wh_emergency(("Failed to spawn worker thread"));
            // TODO handle errors
            {}
    }

    if (WH_SOCKET_TCP == type) {
        cfd = accept(server.fd, nullptr, 0);
    } else {
        cfd = server.fd;
    }
go_reread:

    bytes = recvfrom(cfd, buffer.ptr, buffer.bytes, 0, nullptr, nullptr);

    if (-1 == bytes && !atomic_load(&ctx.done)) {
        goto go_reread;
    }

    wh_info(("Bytes gotten %i"), bytes);
    atomic_store(&ctx.done, 1);
    pthread_join(handle, nullptr);

    WH_TEST_STREQ(info, (char*)buffer.ptr, (char*)msg.ptr);
    return 0;
}

i64 init(wh_unit_test_s* info) {
    wh_log_set_level(WH_LOG_LEVEL_ALL, 1);

    WH_TEST(info, single_requst(info, WH_SOCKET_UDP, "8081"));
    WH_TEST(info, single_requst(info, WH_SOCKET_TCP, "8082"));

    return 0;
}
