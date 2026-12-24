/* SetFlag(flag, value) */
#include "../game/ov000_story.h"

int Ov000_CmdSetFlag(int *args) {
    data_021057a4[args[0]] = args[1];
    return 1;
}
