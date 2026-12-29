#include "../game/power.h"

int PM_SetLCDPower(int power) {
    if (power != 1) {
        power = 0;
    }
    return PMi_SetLCDPower(power, 0, 0, 1);
}
