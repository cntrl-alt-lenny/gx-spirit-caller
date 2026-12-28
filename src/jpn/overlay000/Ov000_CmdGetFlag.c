/* GetFlag(flag) */
#include "../game/ov000_story.h"

int Ov000_CmdGetFlag(int *args) {
    return gSave_ScriptFlags[args[0]];
}
