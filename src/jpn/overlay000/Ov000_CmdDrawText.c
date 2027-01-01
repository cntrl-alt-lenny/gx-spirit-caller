/* DrawText(text, waits): -1 empties the window. */
#include "../game/ov000_story.h"

int Ov000_CmdDrawText(int *args) {
    Script *script = &gOv000_Script;

    if (gOv000_Script_StateBase.state.text) {
        Memory_FreeBlock(script->state.text);
    }
    if (args[0] == -1) {
        script->state.text = 0;
    } else {
        script->state.text = Ov000_FillInNames(Ov000_GetScriptText(args[0]));
    }
    Ov000_DrawText(script->state.text, args[1]);
    return 1;
}
