#include "../game/ov000_story.h"

int Ov000_CmdSetBrightWait(int *args) {
    return gOv000_Script_StateBase.state.fadeLeft == 0;
}
