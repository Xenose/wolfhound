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
    _context* ctx = ptr;

    wh_for (int, i, 100) {
        wh_debug(("Sending message!"));
        sendto(ctx->client->fd, ctx->msg.ptr, ctx->msg.bytes, 0, nullptr, 0);
        
        if (atomic_load(&ctx->done)) {
            break;
        }
    }

    atomic_store(&ctx->done, 1);
    return nullptr;
}

i64 single_requst(wh_unit_test_s* info, u64 type, char* port) {
    pthread_t handle;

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

    server = wh_socket_init("0.0.0.0", port, type, WH_SOCKET_SERVER);
    client = wh_socket_init(nullptr, port, type, WH_SOCKET_CLIENT);

    if (-1 == server.fd || -1 == client.fd) {
        wh_log_error(("Failed to create sockets [ server : %i ], [ client : %i ]"), server.fd, client.fd);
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

    while (1) {
        bytes = recvfrom(server.fd, buffer.ptr, buffer.bytes, 0, nullptr, nullptr);

        if (-1 == bytes && !atomic_load(&ctx.done)) {
            wh_debug(("Message not in..."));
            continue;
        }

        break;
    }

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
