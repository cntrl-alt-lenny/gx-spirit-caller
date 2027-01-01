#include "game/deck.h"
#include "game/duelist.h"
#include "game/mail_tables.h"
#include "game/player_rewards.h"
#include "game/story_chapters.h"
#include "game/story_events.h"
#include "game/system_calls.h"
#include "game/system_work.h"

extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

/* Loads the script for the end of a duel: what the duelist gives or tells, else the result. */
void StoryEvent_HandleDuelEnd(StoryRequest *event) {
    unsigned int flags, duelist;
    int chapter, part;

    GetSystemWork();
    event->trigger = STORY_TRIGGER_DUEL_END;
    StoryEvent_Prepare(event);
    flags = event->flags;
    duelist = event->duelist;
    if (flags == 0) {
        if (Duelist_IsSpirit(duelist)) {
            chapter = Story_GetChapter();
            part = Story_GetPart();
            event->script = Ov000_LoadScript(chapter, part, duelist,
                DUELIST_SCRIPT_RESULT + RESULT_WON);
        } else {
            Story_LoadResultScript(event);
        }
    } else if (flags & STORY_GIVE_CLOSET_ITEM) {
        unsigned char items[2];
        unsigned int mask = Duelist_GetUngivenClosetItemMask(duelist);
        int choice, kind;

        Duelist_ListClosetItems(duelist, items);
        choice = (mask & 1) ? 1 : 2;
        if (Duelist_GetPerson(duelist) == 5) {
            kind = (choice & 1) ? DUELIST_SCRIPT_PERSON5_ITEM1 : DUELIST_SCRIPT_PERSON5_ITEM2;
        } else {
            kind = items[choice - 1] >= 16 ? DUELIST_SCRIPT_DISK : DUELIST_SCRIPT_CLOTHES;
        }
        Duelist_GiveClosetItem(duelist, choice);
        chapter = Story_GetChapter();
        part = Story_GetPart();
        event->script = Ov000_LoadScript(chapter, part, duelist, kind);
    } else if (flags & STORY_REVEAL_PLACE) {
        chapter = Story_GetChapter();
        part = Story_GetPart();
        event->script = Ov000_LoadScript(chapter, part, duelist, DUELIST_SCRIPT_PLACE);
        Duelist_SetPlaceVisible(duelist, 1);
        Mail_SendFromDuelist(duelist);
    } else if (flags & STORY_GIVE_RECIPE) {
        Recipe_UnlockOfDuelist(duelist);
        Duelist_SetRecipeReceived(duelist, 1);
        chapter = Story_GetChapter();
        part = Story_GetPart();
        event->script = Ov000_LoadScript(chapter, part, duelist, DUELIST_SCRIPT_RECIPE);
    } else if (flags & STORY_GIVE_CARD) {
        Duelist_GiveCard(event, duelist);
    } else if (flags & STORY_GIVE_SPIRIT) {
        Spirit_Obtain(duelist);
        chapter = Story_GetChapter();
        part = Story_GetPart();
        event->script = Ov000_LoadScript(chapter, part, duelist, DUELIST_SCRIPT_SPIRIT);
    }
}
