#include "../game/system_work.h"
extern void SysWork_SetVisitEventSeen(unsigned int seen);

void Area_ClearAllDuelists(void) {
    SavedSystem *w = GetSystemWork();
    int i;
    DuelistState *p = w->people;

    for (i = 0; i < 0x56; i++, p++) {
        p->area = 0;
        p->talkedHere = 0;
    }
    w->duelistsPlaced = 0;
    SysWork_SetVisitEventSeen(0);
}
