#include "../game/ov011_core.h"

int Ov011_IsMapScriptIdle(void) {
    return gOv011_MapScene.work.scriptStep == SCRIPT_STEP_NONE;
}
