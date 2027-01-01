#include "../game/ov000_story.h"

void Ov000_PauseScript(u32 paused) {
    gOv000_Script_StateFromWorkBase.state.isPaused = paused;
}
