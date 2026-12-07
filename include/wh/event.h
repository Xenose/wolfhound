#ifndef _wh_header_event_
#define _wh_header_event_

#include<wh-core/common.h>
#include<wh-types/wolfhound.h>

WH_C()

enum {
    WH_EVENT_UNKNOWN,

    WH_EVENT_TYPE_SOCKET,
    WH_EVENT_TYPE_KEYBOARD,
    WH_EVENT_TYPE_WINDOW,
    WH_EVENT_TYPE_SIGNAL,

    WH_EVENT_SOCKET_IN,
    WH_EVENT_SOCKET_OUT,
    WH_EVENT_KEY_DOWN,
    WH_EVENT_QUIT,
};

typedef struct {
    wh_instance_s* ins;
} _wh_event_init_params_s;

typedef struct {
    struct_type stype;
    u64 type;
} wh_event_s;

/*extern void wh_event_add();
extern void wh_event_remove();
extern void wh_event_pull();*/

//extern void wh_event_init();

WH_C_END()

#endif /* _wh_header_event */
