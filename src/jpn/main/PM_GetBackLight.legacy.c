#include "../game/power.h"

int PM_GetBackLight(int *backlightBit3, int *backlightBit2) {
    unsigned short status;
    int result;
    result = Pm_ReadRegister(0, &status);
    if (result != 0) {
        return result;
    }
    if (backlightBit3 != 0) {
        *backlightBit3 = (status & 8) ? 1 : 0;
    }
    if (backlightBit2 != 0) {
        *backlightBit2 = (status & 4) ? 1 : 0;
    }
    return result;
}

