/* Prepare a copy of the current event while keeping the story day. */
#include "../game/story_events.h"
#include <nitro/mi.h>
#include "../game/system_work.h"

int StoryEvent_CheckPreview(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    Copy32(&system->event, event, sizeof(*event));
    system->keepStoryDay = 1;
    StoryEvent_Prepare(event);
    system->keepStoryDay = 0;
    return !(event->chapterScript == 0 && event->flags == 0);
}
