#include<wh-abs/events.h>

void _wh_set_keycallback(wh_instance_s* ins, void* userdata) {
}

int _wh_event_add(u64 type) {
    switch(type) {
        case WH_EVENT_TYPE_SOCKET:
        case WH_EVENT_TYPE_KEYBOARD:
        case WH_EVENT_TYPE_WINDOW:
        case WH_EVENT_TYPE_SIGNAL:
    }

    return -1;
}

int _wh_abstration_layer_events_init(wh_instance_s* ins) {
    switch(ins->graphics.mode_window) {
    }

    return 0;
}
