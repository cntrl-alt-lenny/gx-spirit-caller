#include "../game/system_calls.h"

#include <nitro/mi.h>

#define PIXELS(n) ((n) << 12)

/* The state of a new game. */
void SysWork_Init(void) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 i;
    DuelistState *person;

    Fill32(0, system, sizeof(*system));
    person = system->people;
    for (i = 0; i < sizeof(system->people) / sizeof(system->people[0]); i++, person++) {
        person->met = -1;
    }
    system->playerX = PIXELS(80);
    system->playerY = PIXELS(318);
    system->day = 1;
    system->area = 2;
    system->chapter = 1;
    system->part = 1;
    system->partStep = 1;
    system->holdPart = 0;
    system->chapterEnabled = 1;
    system->noFade = 1;
    system->keepMusic = 3;
    system->openPlaces = 0x177;     /* map places 1 to 3, 5 to 7 and 9 */
    SAVED_SYSTEM()->northOpen = 0;
    SysWork_OpenPlace(FIRST_ACADEMY_PLACE);
    SysWork_OpenPlace(FIRST_ACADEMY_PLACE + 1);
    SysWork_OpenPlace(FIRST_ACADEMY_PLACE + 2);
}
