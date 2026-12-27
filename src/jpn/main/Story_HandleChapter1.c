/* Chapter 1. */
#include "../game/system_work.h"

extern int *MapPlace_GetBits(void);

void Story_HandleChapter1(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int state;
    int sub;
    int *p;

    if (system->unk8d8 == 0) {
        return;
    }

    state = system->part;
    if (state == 1) {
        goto state1;
    }
    if (state == 2) {
        goto state2;
    }
    if (state == 3) {
        event->chapterScript = 0x00010300;
    }
    return;

state1:
    sub = system->unk924;
    if (sub == 1) {
        goto sub1;
    }
    if (sub == 2) {
        goto sub2;
    }
    if (sub == 3) {
        goto sub3;
    }
    return;

sub1:
    system->unk924 = 3;
sub3:
    event->chapterScript = 0x00010100;
    return;

sub2:
    event->chapterScript = 0x00010101;
    p = MapPlace_GetBits();
    *p |= 0x2000;
    return;

state2:
    event->chapterScript = 0x00010200;
}
