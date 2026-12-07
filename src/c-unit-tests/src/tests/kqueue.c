#include<wh-testing/unit.h>
#include<wh-sys/data/list.h>
#include<wh-sys/debug/logger.h>
#include<wh-posix/sys/event.h>
#include<wh-posix/fcntl.h>
#include<wh-posix/time.h>

typedef struct {
    int handle;
    kevent_t event;
    kevent_t trigger_event;
} _kqueue_info;


i64 test_file(wh_unit_test_s* info, _kqueue_info* k) {
    int fd = open("README.md", O_RDONLY);
    int status = 0;
    timespec_t timeout = { .tv_sec = 1 };

    if (-1 == fd) {
        WH_TEST_FAIL(info);
        wh_error(("Failed to open file!"));
        goto go_error_exit;
    }

    EV_SET(&k->event, fd, EVFILT_VNODE, EV_ADD | EV_CLEAR, NOTE_WRITE, 0, nullptr);

    status = kevent(k->handle, &k->event, 1, nullptr, 0, nullptr);

    if (-1 == status) {
        WH_TEST_FAIL(info);
        wh_error(("Failed to attach file to event!"));
        goto go_error_close;
    }

    status = kevent(k->handle, nullptr, 0, &k->trigger_event, 1, &timeout);

    if (-1 == status) {
        wh_error(("Event failed!"));
        goto go_error_close;
    }

go_error_close:
    close(fd);
go_error_exit:
    return 0;
}

i64 init(wh_unit_test_s* info) {
    wh_log_set_level(WH_LOG_LEVEL_ALL, 1);
    _kqueue_info k = { 0 };

    k.handle = kqueue();

    if (-1 == k.handle) {
        WH_TEST_FAIL(info);
    }


    WH_TEST(info, test_file(info, &k));
    return 0;
}
