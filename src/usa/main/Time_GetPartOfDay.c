#include "../game/system_calls.h"

/* A day has sixteen slots of sixteen ticks. Music changes at slots 9 and 12. */
int Time_GetPartOfDay(int time) {
    if (time < 9 * 16) {
        return 0;
    }
    if (time < 12 * 16) {
        return 1;
    }
    return 2;
}
