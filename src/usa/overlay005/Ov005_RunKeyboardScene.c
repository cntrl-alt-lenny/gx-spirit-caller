#include "../game/ov005_local.h"

int Ov005_RunKeyboardScene(void) {
    SceneStep step = gOv005_KeyboardSteps[gOv005_KeyboardState.step];

    if (step != 0) {
        if (step() != 0) {
            gOv005_KeyboardState.step += 1;
            gOv005_KeyboardState.unk4 = 0;
        }
        return 0;
    }
    gOv005_KeyboardState.step = 0;
    gOv005_KeyboardState.fontMemory = 0;
    gOv005_KeyboardState.fontMemorySize = 0;
    return 1;
}
