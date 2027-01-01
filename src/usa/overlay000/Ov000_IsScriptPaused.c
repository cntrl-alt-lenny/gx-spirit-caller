#include "../game/ov000_story.h"

u32 Ov000_IsScriptPaused(void) {
    return gOv000_Script_StateFromWorkBase.state.isPaused;
}
