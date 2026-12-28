/* GetBgNum(): the picture that was there when the script began. */
#include "../game/ov000_story.h"

int Ov000_CmdGetBgNum(int *args) {
    return data_ov000_021c8bac.state.firstPicture;
}
