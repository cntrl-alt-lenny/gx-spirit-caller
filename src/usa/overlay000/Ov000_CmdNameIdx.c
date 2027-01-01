/* NameIdx(text, portraits): as Name, with a text of the scripts for the name. */
#include "../game/ov000_story.h"

int Ov000_CmdNameIdx(int *args) {
    Ov000_DrawName(Ov000_GetScriptText(args[0]));
    gOv000_Script_StateBase.state.speaker = args[1];
    return 1;
}
