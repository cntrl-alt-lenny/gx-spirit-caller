#include "../game/system_start.h"

extern unsigned short gOsReservedTimers;

void Os_ReserveTimer(int bit) {
    gOsReservedTimers |= (1u << bit);
}
