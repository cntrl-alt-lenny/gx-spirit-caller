#include "../game/system_calls.h"

int Weekday_IsMondayToFriday(int weekday) {
    if (weekday >= 1 && weekday <= 5) {
        return 1;
    }
    return 0;
}
