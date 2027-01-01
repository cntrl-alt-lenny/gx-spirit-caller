#include "game/card_properties.h"
#include "game/duelist.h"
#include "game/scene.h"
#include "game/shop_stock.h"
#include "game/store_clerk.h"
#include "game/story_chapters.h"
#include "game/system_calls.h"
#include "game/save.h"

/* The scripts (STORE_...) that have to run in the store: mode 0 when the player comes, 1 when they
 * leave. A present costs its points here. */
int Store_ChooseScripts(int mode) {
    SavedSystem *system = GetSystemWork();
    int scripts = 0;
    int duelist;
    int clerk;
    u32 collected;
    StoryRequest *event;

    switch (mode) {
    case 0:
        clerk = Store_GetClerk();
        if (clerk != CLERK_NONE) {
            if (clerk == CLERK_SEIKO && system->seikoSeen == 0) {
                system->seikoSeen = 1;
                scripts |= STORE_FIRST_SEIKO;
            }
            if (SysWork_GetWeekday() == WEDNESDAY) {
                scripts |= STORE_WEDNESDAY;
            }
            if (Store_TakeNewPackMarks() != 0) {
                scripts |= STORE_NEW_PACKS;
            }
            if (SysWork_CheckFirstShip() != 0 && Story_GetChapter() >= 11) {
                scripts |= STORE_FIRST_SHIP;
            } else if (SysWork_CheckSecondShip() != 0) {
                scripts |= STORE_SECOND_SHIP;
            }
            if (scripts == 0) {
                scripts |= STORE_NOTHING_NEW;
            }
        } else {
            scripts |= STORE_CLOSED;
        }
        break;
    case 1:
        collected = Store_GetCollectedPacks();
        collected &= ~gSave.collectedPacks;
        if (collected != 0) {
            system->preLists = collected;
            gSave.collectedPacks |= collected;
            scripts |= STORE_PACKS_COLLECTED;
        }
        if (Store_GetPresentCount() != 0) {
            switch (Store_GetClerk()) {
            case CLERK_SEIKO:
            case CLERK_SEIKO_LATE:
                duelist = 31;
                gSave.spentElsewhere -= POINTS_PER_PRESENT;
                break;
            case CLERK_TOME:
                duelist = 30;
                gSave.spentAtTome -= POINTS_PER_PRESENT;
                break;
            }
            event = SysWork_GetStoryEvent();
            event->card = Duelist_PickCard(duelist);
            Card_GiveWithData(SysWork_GetStoryEvent()->card, 1);
            scripts |= STORE_PRESENT;
        }
        scripts |= STORE_LEAVE;
        break;
    }
    return scripts;
}
