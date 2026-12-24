#include "../game/ov000_story.h"

char *Ov000_GetScriptText(int text) {
    return gOv000_ScriptTexts.texts + gOv000_ScriptTexts.offsets[text - 1];
}
