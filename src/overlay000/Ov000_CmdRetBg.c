/* RetBg(): back to the picture that was there when the script began. */
#include "game/ov000_story.h"

int Ov000_CmdRetBg(int *args) {
    Ov000_ChangeBackground(data_ov000_021c8c8c.state.firstVariant,
        data_ov000_021c8c8c.state.firstPicture, data_ov000_021c8c8c.state.firstPartOfDay);
    return 1;
}
