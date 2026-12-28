/* func_02049634: set two functions in the friends part; Wifi_HandleLoginResult gives them. */
#include "game/dwc_session.h"

int func_02049634(void (*unk54)(int, int, void *, int),
                  void (*unk58)(int, int, int, int, void *)) {
    if (!gDwcFriends) {
        return 0;
    }
    gDwcFriends->unk54 = unk54;
    gDwcFriends->unk58 = unk58;
    return 1;
}
