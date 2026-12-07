#include<SDL3/SDL.h>
#include<wh/event.h>

/*void _wh_event_pull_sdl3(_wh_event_pull_params params) {
    wh_event_s e = { 0 };
    SDL_Event event = { 0 };
    SDL_PollEvent(&event);

    switch (event.type) {
        case SDL_EVENT_KEY_DOWN:
            wh_log_debug(("Key -> %i"), event.key.scancode);

            if (nullptr != _wh_event_keys[event.key.scancode]) {
                _wh_event_keys[event.key.scancode](&e);
            } 
            break;

        case SDL_EVENT_QUIT:
            params.event->code = WH_EVENT_WINDOW_CLOSE;
            break;
    }
}*/

void _sdl3_event_add(u64 type) {
}
