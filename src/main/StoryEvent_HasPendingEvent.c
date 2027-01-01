#include "game/story_events.h"
#include "game/system_work.h"

/* Whether a look ahead finds a chapter script or another event waiting. */
int StoryEvent_HasPendingEvent(void) {
    StoryRequest event;

    GetSystemWork();
    StoryEvent_CheckPreview(&event);
    return (event.chapterScript != 0 || event.flags != 0) ? 1 : 0;
}
