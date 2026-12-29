#include "../game/duelist.h"

int Area_GetDuelistCountLimit(int x) {
    if (x >= 0x10) {
        return 1;
    }
    return 5;
}
