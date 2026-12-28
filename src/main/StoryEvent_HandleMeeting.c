/* Choose the meeting script and decide whether the next scene will be a spirit duel. */
#include "game/scene2d.h"

typedef unsigned long long u64;
typedef struct {
    u64 state;
    u64 multiplier;
    u64 increment;
} RandomState;

extern RandomState gRandom;
extern int SysWork_GetDuelistThunk(void *system);
extern DuelistState *Duelist_GetState(int duelist);
extern int Duelist_IsFirstMeeting(int duelist);
extern void Duelist_SetMet(int duelist, int met);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);
extern int Duelist_IsSpirit(int id);
extern void SysWork_SetDuelist(int duelist);
extern int Spirit_GetEffect(int id);
extern void SysWork_Clear8E4HighByte(void);        /* sets rareDuelistPoints to 0 */
extern void *Story_LoadDuelistScript(int duelist, int kind);
extern void Duelist_GiveCard(StoryRequest *reward, int duelist);
extern int Ov000_HasScript(int chapter, int part, int duelist, int kind);

/* The kinds of a duelist's script that are used here. */
enum { SCRIPT_TALK = 0, SCRIPT_BEFORE_DUEL = 1, SCRIPT_FIRST_MEETING = 5 };

/* A random number from 0 to 100. */
static inline u32 roll(void) {
    gRandom.state = gRandom.multiplier * gRandom.state + gRandom.increment;
    return (u32)(((u64)(u32)(gRandom.state >> 32) * 101) >> 32);
}

void StoryEvent_HandleMeeting(void) {
    SavedSystem *system = SAVED_SYSTEM();
    int duelist = SysWork_GetDuelistThunk(system);
    int startsDuel = 0;
    int kind;

    if (system->event.flags & STORY_GIVE_CARD) {
        Duelist_GiveCard(&system->event, duelist);
        Duelist_SetMet(duelist, 1);
        SysWork_Clear8E4HighByte();
    } else {
        if (system->event.flags & STORY_TALK_ONLY) {
            kind = SCRIPT_TALK;
        } else {
            kind = SCRIPT_BEFORE_DUEL;
            startsDuel = 1;
        }
        if (Duelist_IsFirstMeeting(duelist) && !(system->event.flags & STORY_SHADOW_DUEL) &&
            !Duelist_IsSpirit(duelist)) {
            int chapter = Story_GetChapter();
            int part = Story_GetPart();

            if (Ov000_HasScript(chapter, part, duelist, SCRIPT_FIRST_MEETING)) {
                kind = SCRIPT_FIRST_MEETING;
            }
        }
        Duelist_SetMet(duelist, 1);
        system->event.script = Story_LoadDuelistScript(duelist, kind);
    }
    if (startsDuel) {
        int chance = Spirit_GetEffect(4);

        system->scriptStep = STORY_AFTER_DUEL;
        if (system->event.flags & STORY_SHADOW_DUEL) {
            gSave.spiritDuelPending = 0;
            system->event.nextScene = 1;
        } else if (chance && roll() < chance) {
            gSave.spiritDuelPending = 1;
            system->scriptStep = STORY_CHECK_DUEL;
            Duelist_GetState(duelist)->talkedHere = 0;
        } else {
            gSave.spiritDuelPending = 0;
            system->event.nextScene = 1;
        }
        system->event.duelist = duelist;
        system->event.kind = 0;
    } else {
        system->event.flags = 0;
        system->event.nextScene = 0;
        system->scriptStep = STORY_READY;
        system->event.duelist = 0;
        SysWork_SetDuelist(0);
    }
}
