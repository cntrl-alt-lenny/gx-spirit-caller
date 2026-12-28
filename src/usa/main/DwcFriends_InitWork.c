/* DwcFriends_InitWork: set up the friends part in the caller's memory. */
#include "../game/dwc_session.h"

void DwcFriends_InitWork(DwcFriendsWork *work, GpConnection **gp, unsigned short *playerName,
                   DwcRecord *friends, int friendCount) {
    gDwcFriends = work;
    work->state = DWC_FRIENDS_IDLE;
    gDwcFriends->gp = gp;
    gDwcFriends->pollCount = 0;
    gDwcFriends->pollTick = 0;
    gDwcFriends->friendCount = friendCount;
    gDwcFriends->friends = friends;
    gDwcFriends->checkedCount = 0;
    gDwcFriends->isChanged = 0;
    gDwcFriends->phase = DWC_UPDATE_START;
    gDwcFriends->doneParts = 0;
    gDwcFriends->unk20 = 0;
    gDwcFriends->unk24 = 0;
    gDwcFriends->playerName = playerName;
    gDwcFriends->updateCallback = 0;
    gDwcFriends->updateArg = 0;
    gDwcFriends->statusCallback = 0;
    gDwcFriends->statusArg = 0;
    gDwcFriends->removedCallback = 0;
    gDwcFriends->removedArg = 0;
    gDwcFriends->buddyCallback = 0;
    gDwcFriends->buddyArg = 0;
    gDwcFriends->unk4c = 0;
    gDwcFriends->unk50 = 0;
    gDwcFriends->unk54 = 0;
    gDwcFriends->unk58 = 0;
}
