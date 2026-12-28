#include "../game/system_work.h"

extern DuelistState *Duelist_GetState(int duelist);

int ReferenceRoom_IsOpen(void) {
    DuelistState *duelist;

    GetSystemWork();
    duelist = Duelist_GetState(0x1b);
    return duelist->area == 0;
}
