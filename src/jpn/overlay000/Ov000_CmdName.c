/* Name(duelist, portraits): writes who speaks, -1 for nobody, and says which portraits talk with
 * the next text, a bit for each. */
#include "../game/ov000_story.h"

int Ov000_CmdName(int *args) {
    Script *script = &gOv000_Script;

    if (args[0] == -1) {
        Ov000_DrawName(0);
    } else {
        Ov000_DrawName(Ov000_GetDuelistName(args[0], -1));
    }
    script->state.speaker = args[1];
    return 1;
}
