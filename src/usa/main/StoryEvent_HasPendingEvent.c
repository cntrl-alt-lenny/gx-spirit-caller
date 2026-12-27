#include "../game/system_work.h"

extern int StoryEvent_CheckPreview(StoryRequest *event); /* test chapter scripts and other events */

int StoryEvent_HasPendingEvent(void) {
    StoryRequest event;

    GetSystemWork();
    StoryEvent_CheckPreview(&event);
    return (event.chapterScript != 0 || event.flags != 0) ? 1 : 0;
}
