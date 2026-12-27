#include "../game/system_calls.h"

void SysWork_MarkStoryDay(void) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->keepStoryDay) {
        return;
    }
    system->storyDay = system->day;
}
