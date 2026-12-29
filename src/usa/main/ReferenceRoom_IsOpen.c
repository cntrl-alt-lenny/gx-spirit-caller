#include "../game/duelist.h"
#include "../game/system_work.h"

int ReferenceRoom_IsOpen(void) {
    DuelistState *duelist;

    GetSystemWork();
    duelist = Duelist_GetState(0x1b);
    return duelist->area == 0;
}
