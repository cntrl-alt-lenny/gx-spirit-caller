#include "../game/story_events.h"
#include "../game/system_work.h"

/* StoryEvent_CheckPreview  test chapter scripts and other events */

int StoryEvent_HasPendingEvent(void) {
    StoryRequest event;

    GetSystemWork();
    StoryEvent_CheckPreview(&event);
    return (event.chapterScript != 0 || event.flags != 0) ? 1 : 0;
}
