/* SetBgRoomBtm(): the background of the lower screen of the player's room. */
#include "../game/ov000_story.h"

int Ov000_CmdSetBgRoomBtm(int *args) {
    Ov012_LoadBackground(0);
    return 1;
}
