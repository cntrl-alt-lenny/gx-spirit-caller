/* Dispatch the chapter again when a handler sets bit two. Restore the previous script step. */
#include "../game/system_work.h"

extern void Story_HandleChapter1(StoryRequest *event);
extern void Story_HandleChapter2(StoryRequest *event);
extern void Story_HandleChapter3(StoryRequest *event);
extern void Story_HandleChapter4(StoryRequest *event);
extern void Story_HandleChapter5(StoryRequest *event);
extern void Story_HandleChapter6(StoryRequest *event);
extern void Story_HandleChapter7(StoryRequest *event);
extern void Story_HandleChapter8(StoryRequest *event);
extern void Story_HandleChapter9(StoryRequest *event);
extern void Story_HandleChapter10(StoryRequest *event);
extern void Story_HandleChapter11(StoryRequest *event);
extern void Story_HandleChapter12(StoryRequest *event);
extern void Story_HandleChapter13(StoryRequest *event);
extern void Story_HandleChapter14(StoryRequest *event);
extern void Story_HandleChapter15(StoryRequest *event);
extern void Story_HandleChapter16(StoryRequest *event);
extern void Story_HandleChapter17(StoryRequest *event);
extern void Story_HandleChapter18(StoryRequest *event);
extern void Story_HandleChapter19(StoryRequest *event);
extern void Story_HandleChapter20(StoryRequest *event);
extern void Story_HandleChapter21(StoryRequest *event);
extern void Story_HandleChapter22(StoryRequest *event);
extern void Story_HandleChapter23(StoryRequest *event);
extern void Story_HandleChapter24(StoryRequest *event);
extern void Story_HandleChapter25(StoryRequest *event);
extern void Story_HandleChapter26(StoryRequest *event);
extern void Story_HandleChapter27(StoryRequest *event);
extern void Story_HandleChapter28(StoryRequest *event);
extern void Story_HandleChapter29(StoryRequest *event);
extern void Story_HandleChapter30(StoryRequest *event);
extern void Story_HandleChapter31(StoryRequest *event);
extern void Story_HandleChapter32(StoryRequest *event);
extern void Story_HandleChapter33(StoryRequest *event);
extern void Story_HandleChapter34(StoryRequest *event);
extern void Story_HandleChapter35(StoryRequest *event);
extern void Story_HandleChapter36(StoryRequest *event);
extern void Story_HandleChapter37(StoryRequest *event);
extern void Story_HandleChapter38(StoryRequest *event);
extern void Story_HandleChapter39(StoryRequest *event);
extern void Story_HandleChapter40(StoryRequest *event);
extern void Story_HandleChapter41(StoryRequest *event);
extern void Story_HandleChapter42(StoryRequest *event);
extern void Story_HandleChapter43(StoryRequest *event);
extern void Story_HandleChapter44(StoryRequest *event);
extern void Story_HandleChapter45(StoryRequest *event);
struct Flags {
    unsigned int low : 2;
    unsigned int again : 1;
};

void Story_DispatchChapter(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int savedStep = system->scriptStep;

    *(unsigned int *)((char *)system + 0x8e0) |= 4;
    system->scriptStep = 10;
    while (((struct Flags *)((char *)system + 0x8e0))->again) {
        *(unsigned int *)((char *)system + 0x8e0) &= ~4;
        switch (system->chapter) {
        case 1:
            Story_HandleChapter1(event);
            break;
        case 2:
            Story_HandleChapter2(event);
            break;
        case 3:
            Story_HandleChapter3(event);
            break;
        case 4:
            Story_HandleChapter4(event);
            break;
        case 5:
            Story_HandleChapter5(event);
            break;
        case 6:
            Story_HandleChapter6(event);
            break;
        case 7:
            Story_HandleChapter7(event);
            break;
        case 8:
            Story_HandleChapter8(event);
            break;
        case 9:
            Story_HandleChapter9(event);
            break;
        case 10:
            Story_HandleChapter10(event);
            break;
        case 11:
            Story_HandleChapter11(event);
            break;
        case 12:
            Story_HandleChapter12(event);
            break;
        case 13:
            Story_HandleChapter13(event);
            break;
        case 14:
            Story_HandleChapter14(event);
            break;
        case 15:
            Story_HandleChapter15(event);
            break;
        case 16:
            Story_HandleChapter16(event);
            break;
        case 17:
            Story_HandleChapter17(event);
            break;
        case 18:
            Story_HandleChapter18(event);
            break;
        case 19:
            Story_HandleChapter19(event);
            break;
        case 20:
            Story_HandleChapter20(event);
            break;
        case 21:
            Story_HandleChapter21(event);
            break;
        case 22:
            Story_HandleChapter22(event);
            break;
        case 23:
            Story_HandleChapter23(event);
            break;
        case 24:
            Story_HandleChapter24(event);
            break;
        case 25:
            Story_HandleChapter25(event);
            break;
        case 26:
            Story_HandleChapter26(event);
            break;
        case 27:
            Story_HandleChapter27(event);
            break;
        case 28:
            Story_HandleChapter28(event);
            break;
        case 29:
            Story_HandleChapter29(event);
            break;
        case 30:
            Story_HandleChapter30(event);
            break;
        case 31:
            Story_HandleChapter31(event);
            break;
        case 32:
            Story_HandleChapter32(event);
            break;
        case 33:
            Story_HandleChapter33(event);
            break;
        case 34:
            Story_HandleChapter34(event);
            break;
        case 35:
            Story_HandleChapter35(event);
            break;
        case 36:
            Story_HandleChapter36(event);
            break;
        case 37:
            Story_HandleChapter37(event);
            break;
        case 38:
            Story_HandleChapter38(event);
            break;
        case 39:
            Story_HandleChapter39(event);
            break;
        case 40:
            Story_HandleChapter40(event);
            break;
        case 41:
            Story_HandleChapter41(event);
            break;
        case 42:
            Story_HandleChapter42(event);
            break;
        case 43:
            Story_HandleChapter43(event);
            break;
        case 44:
            Story_HandleChapter44(event);
            break;
        case 45:
            Story_HandleChapter45(event);
            break;
        }
    }
    if (system->scriptStep == 0) {
        if (system->event.chapterScript != 0) {
            *(unsigned int *)((char *)system + 0x900) |= 0x10000000;
        }
    }
    if (system->scriptStep == 10) {
        system->scriptStep = savedStep;
    }
}
