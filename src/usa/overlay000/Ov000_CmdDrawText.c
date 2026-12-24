/* DrawText(text, waits): -1 empties the window. */
#include "../game/ov000_story.h"

int Ov000_CmdDrawText(int *args) {
    Script *script = &gOv000_Script;

    if (data_ov000_021c8bac.state.text) {
        Task_InvokeLocked(script->state.text);
    }
    if (args[0] == -1) {
        script->state.text = 0;
    } else {
        script->state.text = Ov000_FillInNames(Ov000_GetScriptText(args[0]));
    }
    Ov000_DrawText(script->state.text, args[1]);
    return 1;
}
