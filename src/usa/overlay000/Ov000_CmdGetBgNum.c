/* GetBgNum(): the picture that was there when the script began. */
#include "../game/ov000_story.h"

int Ov000_CmdGetBgNum(int *args) {
    return gOv000_Script_StateBase.state.firstPicture;
}
