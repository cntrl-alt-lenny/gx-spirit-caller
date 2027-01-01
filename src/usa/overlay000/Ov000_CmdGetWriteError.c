/* GetWriteError(): in spite of the name the result is 1 when the last SaveGame had no error. */
#include "../game/ov000_story.h"

int Ov000_CmdGetWriteError(int *args) {
    return gOv000_Script_StateBase.state.isSaved;
}
