/* The first eligible reward gets the roll. A failed roll does not try a later reward. */
#include "../game/system_work.h"

typedef unsigned long long u64;
struct Rng {
    u64 state, mult, add;
};
extern struct Rng data_02102b84;
extern signed char data_020b5a8c[];
extern int SysWork_GetDuelistThunk(void *p);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern int Duelist_GetPerson(int duelist);
extern unsigned int Duelist_GetArea(int duelist);
extern int SysWork_GetPointDistance(void);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int Ov000_HasDuelScript(int chapter, int part, int duelist, int);
extern unsigned int SysWork_GetDuelResult(void);
extern int Duelist_IsSpirit(int id);
extern int Spirit_GetObtainChance(int duelist);
extern unsigned int Duelist_GetMissingItems(int duelist);
extern int Duelist_GetClosetItemChance(int);
extern int Duelist_IsPlaceVisible(int duelist);
extern int Duelist_CanRollPlaceReveal(int duelist);
extern int Duelist_GetPlaceRevealChance(int);
extern int Duelist_GetBaseRecipeChance(int duelist);
extern int func_02018d64(int duelist);
extern int Duelist_GetRecipeRewardChance(int id);
extern int Duelist_GetCardGiftChance(int duelist);

#define RANDOM() (data_02102b84.state = \
    data_02102b84.mult * data_02102b84.state + data_02102b84.add, \
    (unsigned int)(((u64)(unsigned int)(data_02102b84.state >> 32) * 101) >> 32))

int StoryEvent_CheckDuelist(StoryRequest *event) {
    int duelist = SysWork_GetDuelistThunk(GetSystemWork());
    unsigned int trigger = StoryEvent_GetTrigger(event);
    unsigned int roll;
    int chapter;

    Duelist_GetPerson(duelist);
    switch (trigger) {
    case 2:
        Duelist_GetArea(0);
        SysWork_GetPointDistance();
        break;
    case 6:
        if (duelist == 0x2f) {
            event->flags |= 0x10;
            break;
        }
        chapter = Story_GetChapter();
        if (Ov000_HasDuelScript(chapter, Story_GetPart(), duelist, 1)) {
            if (data_020b5a8c[duelist * 7] == 2) {
                event->flags |= 0x200;
            } else {
                event->flags |= 0x100;
            }
        } else {
            event->flags |= 0x80;
        }
        break;
    case 7:
        duelist = event->duelist;
        if (SysWork_GetDuelResult()) {
            break;
        }
        if (Duelist_IsSpirit(duelist)) {
            roll = RANDOM();
            if (roll < Spirit_GetObtainChance(duelist)) {
                event->flags |= 0x20;
            }
        } else if (Duelist_GetMissingItems(duelist)) {
            roll = RANDOM();
            if (roll < Duelist_GetClosetItemChance(duelist)) {
                event->flags |= 2;
            }
        } else if (!Duelist_IsPlaceVisible(duelist) && Duelist_CanRollPlaceReveal(duelist)) {
            roll = RANDOM();
            if (roll < Duelist_GetPlaceRevealChance(duelist)) {
                event->flags |= 4;
            }
        } else if (Duelist_IsPlaceVisible(duelist)) {
            if (Duelist_GetBaseRecipeChance(duelist) && !func_02018d64(duelist)) {
                roll = RANDOM();
                if (roll < Duelist_GetRecipeRewardChance(duelist)) {
                    event->flags |= 8;
                }
            } else {
                roll = RANDOM();
                if (roll < Duelist_GetCardGiftChance(duelist)) {
                    event->flags |= 0x10;
                }
            }
        }
        break;
    case 8:
        break;
    }
    return 0;
}
