#include "../game/system_work.h"

int Story_GetEventState(void) {
    return SAVED_SYSTEM()->scriptStep;
}
