#include "game/scene_random.h"
#include "game/duelist.h"
#include "game/spirit_tables.h"
#include "game/story_chapters.h"
#include "game/story_events.h"
#include "game/system_calls.h"
#include "game/system_work.h"

extern int SysWork_GetPointDistance(void);
extern int Ov000_HasPreDuelScript(int chapter, int part, int duelist, int);

/* Sets the flags of a meeting (talk, duel, shadow duel) or, after a won duel, of one reward.
 * The first eligible reward gets the roll; a failed roll does not try a later reward. The
 * original calls GetSystemWork, Duelist_GetPerson, Duelist_GetArea and SysWork_GetPointDistance
 * and does not use the results. */
int StoryEvent_CheckDuelist(StoryRequest *event) {
    int duelist;
    unsigned int trigger;
    unsigned int roll;
    int chapter;

    GetSystemWork();
    duelist = SysWork_GetDuelistThunk();
    trigger = StoryEvent_GetTrigger(event);
    Duelist_GetPerson(duelist);
    switch (trigger) {
    case 2:
        Duelist_GetArea(0);
        SysWork_GetPointDistance();
        break;
    case STORY_TRIGGER_MEETING:
        if (duelist == DUELIST_RARE) {
            event->flags |= STORY_GIVE_CARD;
            break;
        }
        chapter = Story_GetChapter();
        if (Ov000_HasPreDuelScript(chapter, Story_GetPart(), duelist, 1)) {
            if (gDuelistParams[duelist].kind == CHAR_SHADOW) {
                event->flags |= STORY_SHADOW_DUEL;
            } else {
                event->flags |= STORY_DUEL;
            }
        } else {
            event->flags |= STORY_TALK_ONLY;
        }
        break;
    case STORY_TRIGGER_DUEL_END:
        duelist = event->duelist;
        if (SysWork_GetDuelResult() != RESULT_WON) {
            break;
        }
        if (Duelist_IsSpirit(duelist)) {
            roll = Random_Below(101);
            if (roll < Spirit_GetObtainChance(duelist)) {
                event->flags |= STORY_GIVE_SPIRIT;
            }
        } else if (Duelist_GetUngivenClosetItemMask(duelist)) {
            roll = Random_Below(101);
            if (roll < Duelist_GetClosetItemChance(duelist)) {
                event->flags |= STORY_GIVE_CLOSET_ITEM;
            }
        } else if (!Duelist_IsPlaceVisible(duelist) && Duelist_CanRollPlaceReveal(duelist)) {
            roll = Random_Below(101);
            if (roll < Duelist_GetPlaceRevealChance(duelist)) {
                event->flags |= STORY_REVEAL_PLACE;
            }
        } else if (Duelist_IsPlaceVisible(duelist)) {
            if (Duelist_GetBaseRecipeChance(duelist) && !Duelist_HasReceivedRecipe(duelist)) {
                roll = Random_Below(101);
                if (roll < Duelist_GetRecipeRewardChance(duelist)) {
                    event->flags |= STORY_GIVE_RECIPE;
                }
            } else {
                roll = Random_Below(101);
                if (roll < Duelist_GetCardGiftChance(duelist)) {
                    event->flags |= STORY_GIVE_CARD;
                }
            }
        }
        break;
    case STORY_TRIGGER_SLEEP:
        break;
    }
    return 0;
}
