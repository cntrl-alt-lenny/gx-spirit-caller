#include "../game/ov000_story.h"

void Ov000_FreeScript(void) {
    Script *script = &gOv000_Script;

    if (gOv000_Script_StateFromWorkBase.state.code == 0) {
        return;
    }
    Memory_FreeBlock(script->state.code);
    script->state.code = 0;
}
