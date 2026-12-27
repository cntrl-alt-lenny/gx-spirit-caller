#include "../game/system_calls.h"

#include <nitro/mi.h>

void SysWork_Init(void) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 i;
    DuelistState *person;

    Fill32(0, system, sizeof(*system));
    person = system->people;
    for (i = 0; i < 86; i++, person++) {
        person->met = -1;
    }
    system->playerX = 80 << 12;
    system->playerY = 318 << 12;
    system->day = 1;
    system->area = 2;
    system->chapter = 1;
    system->part = 1;
    system->unk924 = 1;
    system->unk928 = 0;
    system->unk8d8 = 1;
    system->noFade = 1;
    system->keepMusic = 3;
    system->openPlaces = 0x177;
    SAVED_SYSTEM()->northOpen = 0;
    SysWork_OpenPlace(FIRST_ACADEMY_PLACE);
    SysWork_OpenPlace(FIRST_ACADEMY_PLACE + 1);
    SysWork_OpenPlace(FIRST_ACADEMY_PLACE + 2);
}
