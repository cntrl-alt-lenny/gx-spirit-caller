#include "../game/system_work.h"

extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

void Story_LoadResultScript(StoryRequest *event) {
    unsigned int duelist = event->duelist;
    unsigned int result = SysWork_GetDuelResult();
    int chapter = Story_GetChapter();
    int part = Story_GetPart();
    event->script = Ov000_LoadScript(chapter, part, duelist, result + 2);
}
