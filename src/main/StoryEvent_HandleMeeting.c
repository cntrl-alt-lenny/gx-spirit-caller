/* Choose the meeting script and decide whether the next scene will be a spirit duel. */
#include "game/scene2d.h"

typedef unsigned long long u64;
typedef struct {
    u64 state;
    u64 multiplier;
    u64 increment;
} RandomState;

extern RandomState data_02102c64;
extern int SysWork_GetDuelistThunk(void *p);
extern void *Duelist_GetState(int duelist);
extern int Duelist_IsFirstMeeting(int duelist);
extern void Duelist_SetMet(int duelist, int met);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int Duelist_IsSpirit(int id);
extern void SysWork_SetDuelist(int duelist);
extern int Spirit_GetEffect(int id);
extern void func_0201a3a0(void);
extern void *Story_LoadDuelistScript(int duelist, int mode);
extern void Duelist_GiveCard(StoryRequest *reward, int duelist);
extern int Ov000_HasScript(int chapter, int part, int duelist, int kind);

static inline unsigned int roll(void) {
    data_02102c64.state = data_02102c64.multiplier * data_02102c64.state + data_02102c64.increment;
    return (unsigned int)(((u64)(unsigned int)(data_02102c64.state >> 32) * 101) >> 32);
}

void StoryEvent_HandleMeeting(void) {
    SavedSystem *system = SAVED_SYSTEM();
    int duelist = SysWork_GetDuelistThunk(system);
    int active = 0;
    int kind;

    if (system->event.flags & 0x10) {
        Duelist_GiveCard(&system->event, duelist);
        Duelist_SetMet(duelist, 1);
        func_0201a3a0();
    } else {
        if (system->event.flags & 0x80) {
            kind = 0;
        } else {
            kind = 1;
            active = 1;
        }
        if (Duelist_IsFirstMeeting(duelist) && !(system->event.flags & 0x200) &&
            !Duelist_IsSpirit(duelist)) {
            int chapter = Story_GetChapter();
            int part = Story_GetPart();

            if (Ov000_HasScript(chapter, part, duelist, 5)) {
                kind = 5;
            }
        }
        Duelist_SetMet(duelist, 1);
        system->event.script = Story_LoadDuelistScript(duelist, kind);
    }
    if (active) {
        int chance = Spirit_GetEffect(4);

        system->scriptStep = 2;
        if (system->event.flags & 0x200) {
            gSave.spiritDuelPending = 0;
            system->event.nextScene = 1;
        } else if (chance && roll() < chance) {
            gSave.spiritDuelPending = 1;
            system->scriptStep = 1;
            *(unsigned int *)((char *)Duelist_GetState(duelist) + 8) &= ~0x100;
        } else {
            gSave.spiritDuelPending = 0;
            system->event.nextScene = 1;
        }
        system->event.duelist = duelist;
        *(u32 *)((char *)&system->event + 0x1c) &= ~0x1f0000;
    } else {
        system->event.flags = 0;
        system->event.nextScene = 0;
        system->scriptStep = 0;
        system->event.duelist = 0;
        SysWork_SetDuelist(0);
    }
}
