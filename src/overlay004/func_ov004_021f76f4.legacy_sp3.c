/* What the stylus does with a scroll bar. */

#include "ov004_wifi.h"

enum {
    BAR_IDLE,
    BAR_DRAGGED,
    BAR_ARROW_UP,
    BAR_ARROW_DOWN
};

/* The parts of a scroll bar the stylus can touch. */
enum {
    BAR_PART_THUMB = 1,
    BAR_PART_ARROW_UP,
    BAR_PART_ARROW_DOWN,
    BAR_PART_TRACK
};

/* What a scroll bar reports to its screen. */
enum {
    BAR_EVENT_NONE = 0,
    BAR_EVENT_GRABBED = 1,
    BAR_EVENT_UP_RELEASED = 5,
    BAR_EVENT_DOWN_RELEASED = 7
};

/* Lets the stylus work the scroll bar for one frame. */
void func_ov004_021f76f4(UiTask *task, void *arg) {
    data_ov004_02293c28->event = BAR_EVENT_NONE;
    switch (data_ov004_02293c28->state) {
    case BAR_IDLE:
        if (data_ov004_02293c28->disabled) {
            return;
        }
        switch (func_ov004_021f747c()) {
        case BAR_PART_THUMB:
            if (data_ov004_02293c28->size == 0) {
                return;
            }
            func_ov004_021f8be8(0x16);
            func_ov004_021f8bc8(0);
            data_ov004_02293c28->event = BAR_EVENT_GRABBED;
            func_ov004_021ffae8(&data_ov004_02293c28->grabbedAt);
            data_ov004_02293c28->grabbedPosition = data_ov004_02293c28->position;
            data_ov004_02293c28->state = BAR_DRAGGED;
            break;
        case BAR_PART_ARROW_UP:
            func_ov004_021f757c(BAR_ARROW_UP);
            break;
        case BAR_PART_ARROW_DOWN:
            func_ov004_021f757c(BAR_ARROW_DOWN);
            break;
        case BAR_PART_TRACK:
            func_ov004_021f7508();
            break;
        }
        break;
    case BAR_DRAGGED:
        func_ov004_021f7624();
        break;
    case BAR_ARROW_UP:
        if (func_ov004_021f7430(BAR_PART_ARROW_UP) != BAR_PART_ARROW_UP) {
            data_ov004_02293c28->event = BAR_EVENT_UP_RELEASED;
            data_ov004_02293c28->state = BAR_IDLE;
        } else if (func_ov004_021f747c() == BAR_PART_ARROW_UP) {
            func_ov004_021f757c(BAR_ARROW_UP);
        }
        break;
    case BAR_ARROW_DOWN:
        if (func_ov004_021f7430(BAR_PART_ARROW_DOWN) != BAR_PART_ARROW_DOWN) {
            data_ov004_02293c28->event = BAR_EVENT_DOWN_RELEASED;
            data_ov004_02293c28->state = BAR_IDLE;
        } else if (func_ov004_021f747c() == BAR_PART_ARROW_DOWN) {
            func_ov004_021f757c(BAR_ARROW_DOWN);
        }
        break;
    }
}
