#include<wh-testing/unit.h>
#include<wh-sys/debug/logger.h>

i64 simple(wh_unit_test_s* info) {
    return 0;
}

i64 init(wh_unit_test_s* info) {
    wh_log_set_level(WH_LOG_LEVEL_ALL, 0);

    WH_TEST(info, simple(info));
    return 0;
}
