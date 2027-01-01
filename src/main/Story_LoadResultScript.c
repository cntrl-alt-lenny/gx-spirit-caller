#include "game/story_chapters.h"
#include "game/story_events.h"
#include "game/system_calls.h"
#include "game/system_work.h"

extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

void Story_LoadResultScript(StoryRequest *event) {
    unsigned int duelist = event->duelist;
    unsigned int result = SysWork_GetDuelResult();
    int chapter = Story_GetChapter();
    int part = Story_GetPart();

    event->script = Ov000_LoadScript(chapter, part, duelist, result + DUELIST_SCRIPT_RESULT);
}
