#include "game/dwc_session.h"

/* DwcFriendsWork.unk20: DwcFriends_InitWork clears it; what sets it is not known. */
int func_02048300(void) {
    return gDwcFriends->unk20;
}
