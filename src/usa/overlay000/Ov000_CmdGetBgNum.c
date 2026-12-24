/* GetBgNum(): the picture that was there when the script began. */
#include "../game/ov000_story.h"

int Ov000_CmdGetBgNum(void) {
    return data_ov000_021c8bac.state.firstPicture;
}
