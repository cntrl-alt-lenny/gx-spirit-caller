#include "../game/os_state.h"
#include "../game/system_start.h"

void Os_ReserveTimer(int bit) {
    gOsReservedTimers |= (1u << bit);
}
