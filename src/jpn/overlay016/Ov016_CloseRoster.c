#include "../game/ov016_core.h"

/* Puts the layers of the upper screen back in place and frees its sprites. */
int Ov016_CloseRoster(Roster *roster) {
    REG_BG1OFS = 0;
    REG_BG2OFS = 0;
    Ov016_FreeFriendInfo(&gOv016_FriendInfo);
    return 1;
}
