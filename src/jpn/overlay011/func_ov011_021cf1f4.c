#include "../game/ov011_core.h"

/* Request a script for the map update to start. */
void Ov011_RequestMapScript(void) {
    gOv011_MapScene.work.scriptStep = SCRIPT_STEP_START;
}
