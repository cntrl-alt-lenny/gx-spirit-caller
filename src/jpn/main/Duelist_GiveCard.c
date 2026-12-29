#include "../game/card_properties.h"
#include "../game/duelist.h"
#include "../game/story_chapters.h"

struct SavedSystem;
extern void *Ov000_LoadScript(int chapter, int part, int duelist, int kind);

#include "../game/system_work.h"

void Duelist_GiveCard(StoryRequest *reward, int duelist) {
    int extra;
    int chapter;
    int part;

    GetSystemWork();
    reward->card = Duelist_PickCard(duelist);
    Card_GiveWithData(reward->card, 1);
    if (duelist != 0x2f) {
        extra = 0;
    } else {
        extra = Duelist_IsFirstMeeting(duelist);
    }
    chapter = Story_GetChapter();
    part = Story_GetPart();
    reward->script = Ov000_LoadScript(chapter, part, duelist, extra + 10);
}
