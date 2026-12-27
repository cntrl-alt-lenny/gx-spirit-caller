/* Chapter 7. */
#include "../game/scene2d.h"

typedef unsigned long long u64;
extern int SysWork_GetPartOfDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern unsigned int Save_GetSchoolLevel(void);
extern int SysWork_GetPlace(void);
extern void MapPlace_Open(int place);
extern void SysWork_SetMusic(unsigned int music);
extern void Spirit_Obtain(int duelist);
extern void SysWork_MarkStoryDay(void);
extern void SysWork_ClearMusic(void);
extern void Mail_SendSpecial(int index);
struct Rng {
    u64 state, mult, add;
};
extern struct Rng data_02102b84;
struct Table {
    unsigned char spirits[3];
};
extern struct Table data_020b58a8;

void Story_HandleChapter7(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != 8) {
            return;
        }
        if ((int)Save_GetSchoolLevel() < 6) {
            return;
        }
        event->chapterScript = 0x70100;
        *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        MapPlace_Open(13);
        SysWork_SetMusic(19);
        return;
    case 2:
        if (SysWork_GetPlace() != 0x72) {
            return;
        }
        if (system->keepStoryDay == 0) {
            struct Table table = data_020b58a8;
            unsigned int value;
            unsigned int language;

            data_02102b84.state = data_02102b84.mult * data_02102b84.state + data_02102b84.add;
            language = gSave.language;
            value = table.spirits[(u64)(unsigned int)(data_02102b84.state >> 32) * 3 >> 32];
            CardData_Load(language);
            Spirit_Obtain(value);
            CardData_Free();
            system->firstSpirit = value;
        }
        event->chapterScript = 0x70200;
        SysWork_MarkStoryDay();
        *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
        SysWork_ClearMusic();
        return;
    case 3:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        event->chapterScript = 0x70300;
        SysWork_MarkStoryDay();
        if (system->keepStoryDay != 0) {
            return;
        }
        Mail_SendSpecial(3);
        return;
    }
}
