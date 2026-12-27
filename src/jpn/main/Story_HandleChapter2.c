/* Chapter 2. */
#include "../game/system_work.h"

extern int *MapPlace_GetBits(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter2(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int *p;

    if (system->unk8d8 == 0) {
        return;
    }

    switch (system->part) {
    case 0:
        break;
    case 1:
        event->chapterScript = 0x00020100;
        break;
    case 2:
        event->chapterScript = 0x00020200;
        p = MapPlace_GetBits();
        *p &= ~0x2000;
        break;
    case 3:
        event->chapterScript = 0x00020300;
        break;
    case 4:
        event->chapterScript = 0x00020400;
        break;
    case 5:
        if (StoryEvent_GetTrigger(event) == 4) {
            event->chapterScript = 0x00020500;
        }
        break;
    case 6:
        if (StoryEvent_GetTrigger(event) == 5) {
            event->chapterScript = 0x00020600;
        }
        break;
    case 7:
        event->chapterScript = 0x00020700;
        break;
    case 8:
        event->chapterScript = 0x00020800;
        break;
    case 9:
        event->chapterScript = 0x00020900;
        break;
    case 10:
        event->chapterScript = 0x00020a00;
        break;
    default:
        break;
    }
}
