#include<wh-abs/init.h>
#include<wh-abs/events.h>


int _wh_abstration_layer_init(wh_instance_s* ins) {
    switch(ins->graphics.mode_window) {
        _wh_abstration_layer_events_init(ins);
    }

    return 0;
}
