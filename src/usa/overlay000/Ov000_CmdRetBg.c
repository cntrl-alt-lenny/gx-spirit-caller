/* RetBg(): back to the picture that was there when the script began. */
#include "../game/ov000_story.h"

int Ov000_CmdRetBg(int *args) {
    Ov000_ChangeBackground(gOv000_Script_StateBase.state.firstVariant,
        gOv000_Script_StateBase.state.firstPicture, gOv000_Script_StateBase.state.firstPartOfDay);
    return 1;
}
