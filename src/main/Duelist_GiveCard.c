#include "game/card_properties.h"
#include "game/duelist.h"
#include "game/story_chapters.h"
#include "game/story_events.h"
#include "game/system_work.h"

extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

void Duelist_GiveCard(StoryRequest *reward, int duelist) {
    int extra;
    int chapter;
    int part;

    GetSystemWork();
    reward->card = Duelist_PickCard(duelist);
    Card_GiveWithData(reward->card, 1);
    if (duelist != DUELIST_RARE) {
        extra = 0;
    } else {
        extra = Duelist_IsFirstMeeting(duelist);
    }
    chapter = Story_GetChapter();
    part = Story_GetPart();
    /* 1 more at a first meeting: DUELIST_SCRIPT_CARD_FIRST_MEETING */
    reward->script = Ov000_LoadScript(chapter, part, duelist, extra + DUELIST_SCRIPT_CARD);
}
