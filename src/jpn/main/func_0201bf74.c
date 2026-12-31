/* Choose the meeting script and decide whether the next scene will be a spirit duel.
 * Differs from Europe: before a spirit duel the European game also clears the duelist's talkedHere
 * mark. Here the mark stays as it was. */
#include "../game/scene_random.h"
#include "../game/duelist.h"
#include "../game/spirit_tables.h"
#include "../game/story_chapters.h"
#include "../game/story_events.h"
#include "../game/system_calls.h"
#include "../game/scene2d.h"

/* SysWork_ResetRareDuelistPoints  sets rareDuelistPoints to 0 */

typedef unsigned long long u64;
extern int Ov000_HasScript(int chapter, int part, int duelist, int kind);

/* The kinds of a duelist's script that are used here. */
enum { SCRIPT_TALK = 0, SCRIPT_BEFORE_DUEL = 1, SCRIPT_FIRST_MEETING = 5 };

/* A random number from 0 to 100. */
static inline u32 roll(void) {
    gRandom.seed = gRandom.multiplier * gRandom.seed + gRandom.increment;
    return (u32)(((u64)(u32)(gRandom.seed >> 32) * 101) >> 32);
}

void StoryEvent_HandleMeeting(void) {
    SavedSystem *system = SAVED_SYSTEM();
    int duelist = SysWork_GetDuelistThunk();
    int startsDuel = 0;
    int kind;

    if (system->event.flags & STORY_GIVE_CARD) {
        Duelist_GiveCard(&system->event, duelist);
        Duelist_SetMet(duelist, 1);
        SysWork_ResetRareDuelistPoints();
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
