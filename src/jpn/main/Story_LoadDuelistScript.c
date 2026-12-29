#include "../game/story_chapters.h"
#include "../game/story_events.h"
#include "../game/system_calls.h"

extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

void *Story_LoadDuelistScript(int duelist, int mode) {
    int chapter;
    int part;
    SysWork_ReturnZeroStub();
    chapter = Story_GetChapter();
    part = Story_GetPart();
    return Ov000_LoadScript(chapter, part, duelist, mode);
}
