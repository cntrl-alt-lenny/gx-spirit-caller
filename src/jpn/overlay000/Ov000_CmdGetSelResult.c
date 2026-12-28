/* GetSelResult(): the choice from 1; 0: back. */
#include "../game/ov000_story.h"

int Ov000_CmdGetSelResult(int *args) {
    return Ov000_GetMenuChoice();
}
