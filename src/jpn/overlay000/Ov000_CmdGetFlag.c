/* GetFlag(flag) */
#include "../game/ov000_story.h"

int Ov000_CmdGetFlag(int *args) {
    return gSave.scriptFlags[args[0]];
}
