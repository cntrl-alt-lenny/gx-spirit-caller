#include "../game/dwc_friends.h"
#include <nitro/mi.h>
#include "../game/dwc_session.h"

void DwcFriends_DeleteEntry(DwcRecord *friends, int removedIndex, int sameAsIndex) {
    if (gDwcFriends == 0) {
        return;
    }
    MI_CpuFill8(&friends[removedIndex], 0, 0xc);
    if (gDwcFriends->removedCallback != 0) {
        gDwcFriends->removedCallback(removedIndex, sameAsIndex, gDwcFriends->removedArg);
    }
}
