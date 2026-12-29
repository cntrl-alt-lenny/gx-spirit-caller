#include "game/ov000_story.h"

void Ov000_FreeScript(void) {
    Script *script = &gOv000_Script;

    if (data_ov000_021c8c40.state.code == 0) {
        return;
    }
    Memory_FreeBlock(script->state.code);
    script->state.code = 0;
}
