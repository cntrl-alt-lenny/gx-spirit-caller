/* Differs from Europe: the first ship's script (16) plays in any chapter. In Europe it waits until
 * chapter 11. */
#include "../game/card_properties.h"
#include "../game/duelist.h"
#include "../game/scene.h"
#include "../game/shop_stock.h"
#include "../game/system_calls.h"
#include "../game/save.h"

int Store_ChooseScripts(int mode) {
    SavedSystem *work = GetSystemWork();
    int scripts = 0;
    int duelist;
    int clerk;
    u32 collected;
    StoryRequest *entry;

    switch (mode) {
    case 0:
        clerk = Store_GetClerk();
        if (clerk != 0) {
            if (clerk == 2 && work->seikoSeen == 0) {
                work->seikoSeen = 1;
                scripts |= 2;
            }
            if (SysWork_GetWeekday() == 3) {
                scripts |= 4;
            }
            if (Store_TakeNewPackMarks() != 0) {
                scripts |= 8;
            }
            if (SysWork_CheckFirstShip() != 0) {
                scripts |= 16;
            } else if (SysWork_CheckSecondShip() != 0) {
                scripts |= 32;
            }
            if (scripts == 0) {
                scripts |= 64;
            }
        } else {
            scripts |= 1;
        }
        break;
    case 1:
        collected = Store_GetCollectedPacks();
        collected &= ~gSave.collectedPacks;
        if (collected != 0) {
            work->preLists = collected;
            gSave.collectedPacks |= collected;
            scripts |= 128;
        }
        if (Store_GetPresentCount() != 0) {
            switch (Store_GetClerk()) {
            case 2:
            case 3:
                duelist = 31;
                gSave.spentElsewhere -= 5000;
                break;
            case 1:
                duelist = 30;
                gSave.spentAtTome -= 5000;
                break;
            }
            entry = SysWork_GetStoryEvent();
            entry->card = Duelist_PickCard(duelist);
            Card_GiveWithData(SysWork_GetStoryEvent()->card, 1);
            scripts |= 256;
        }
        scripts |= 512;
        break;
    }
    return scripts;
}
