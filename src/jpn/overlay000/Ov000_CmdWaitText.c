#include "../game/ov000_story.h"

int Ov000_CmdWaitText(int *args) {
    return Ov000_IsTextWaitOver() != 0;
}
