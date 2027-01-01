#include "../game/ov000_story.h"

int Ov000_IsScriptDone(void) {
    return gOv000_Script_StateFromWorkBase.state.isDone;
}
