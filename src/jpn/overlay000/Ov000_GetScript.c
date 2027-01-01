#include "../game/ov000_story.h"

void *Ov000_GetScript(void) {
    return gOv000_Script_StateFromWorkBase.state.code;
}
