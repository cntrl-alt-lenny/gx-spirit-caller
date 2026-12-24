#include "../game/ov000_story.h"

void Ov000_FreeScriptTexts(void) {
    if (gOv000_ScriptTexts.offsets == 0) {
        return;
    }
    Task_InvokeLocked(gOv000_ScriptTexts.offsets);
    Task_InvokeLocked(gOv000_ScriptTexts.texts);
    gOv000_ScriptTexts.offsets = 0;
    gOv000_ScriptTexts.texts = 0;
}
