#include "../game/deck.h"
#include "../game/duelist.h"
#include "../game/mail_tables.h"
#include "../game/player_rewards.h"
#include "../game/story_chapters.h"
#include "../game/story_events.h"
#include "../game/system_calls.h"
#include "../game/system_work.h"

extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

void StoryEvent_HandleDuelEnd(StoryRequest *event) {
    unsigned int events, duelist;
    int chapter, part;

    GetSystemWork();
    event->trigger = 7;
    StoryEvent_Prepare(event);
    events = event->flags;
    duelist = event->duelist;
    if (events == 0) {
        if (Duelist_IsSpirit(duelist)) {
            chapter = Story_GetChapter();
            part = Story_GetPart();
            event->script = Ov000_LoadScript(chapter, part, duelist, 2);
        } else {
            Story_LoadResultScript(event);
        }
    } else if (events & 2) {
        unsigned char items[2];
        unsigned int mask = Duelist_GetUngivenClosetItemMask(duelist);
        int choice, mode;

        Duelist_ListClosetItems(duelist, items);
        choice = (mask & 1) ? 1 : 2;
        if (Duelist_GetPerson(duelist) == 5) {
            mode = (choice & 1) ? 12 : 13;
        } else {
            mode = items[choice - 1] >= 16 ? 7 : 6;
        }
        Duelist_GiveClosetItem(duelist, choice);
        chapter = Story_GetChapter();
        part = Story_GetPart();
        event->script = Ov000_LoadScript(chapter, part, duelist, mode);
    } else if (events & 4) {
        chapter = Story_GetChapter();
        part = Story_GetPart();
        event->script = Ov000_LoadScript(chapter, part, duelist, 8);
        Duelist_SetPlaceVisible(duelist, 1);
        Mail_SendFromDuelist(duelist);
    } else if (events & 8) {
        Recipe_UnlockOfDuelist(duelist);
        Duelist_SetRecipeReceived(duelist, 1);
        chapter = Story_GetChapter();
        part = Story_GetPart();
        event->script = Ov000_LoadScript(chapter, part, duelist, 9);
    } else if (events & 0x10) {
        Duelist_GiveCard(event, duelist);
    } else if (events & 0x20) {
        Spirit_Obtain(duelist);
        chapter = Story_GetChapter();
        part = Story_GetPart();
        event->script = Ov000_LoadScript(chapter, part, duelist, 14);
    }
}
