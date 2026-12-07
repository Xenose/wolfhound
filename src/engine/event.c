#include<wh/event.h>

#ifdef WH_GLFW_FOUND
#endif

#ifdef WH_SDL2_FOUND
#endif

#ifdef WH_SDL3_FOUND
    #include"_sdl3/event.c"
#endif

void _wh_event_add_socket_default() {
}

void (*wh_event_add_keyboard)(u64 type) = nullptr;
void (*wh_event_add_socket)(u64 type) = nullptr;
void (*wh_event_add_signal)(u64 type) = nullptr;
void (*wh_event_add_window)(u64 type) = nullptr;

void (*wh_event_remove)() = nullptr;
void (*wh_event_pull)() = nullptr;

void _wh_event_add(u64 type) {
    switch(type) {
        case WH_EVENT_TYPE_SOCKET:
            wh_event_add_socket(type);
            break;

        case WH_EVENT_TYPE_KEYBOARD:
            wh_event_add_keyboard(type);
            break;

        case WH_EVENT_TYPE_WINDOW:
            wh_event_add_window(type);
            break;

        case WH_EVENT_TYPE_SIGNAL:
            wh_event_add_signal(type);
            break;
    }
}

extern void wh_event_init(_wh_event_init_params_s params) {
    switch(params.ins->graphics.mode_window) {
#ifdef WH_GLFW_FOUND
#endif

#ifdef WH_SDL2_FOUND
#endif

#ifdef WH_SDL3_FOUND
        case WH_WINDOW_MODE_SDL3:
            //wh_event_add = &_sdl3_event_add;
            break;
#endif
        default:
            //wh_event_add = &_wh_event_add;

    }
}
