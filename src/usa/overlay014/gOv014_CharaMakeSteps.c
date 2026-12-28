#include "../game/ov014_core.h"

SceneStep gOv014_CharaMakeSteps[] = {
    Ov014_InitCharaMake,
    Ov014_UpdateCharaMake,
    Ov014_FinishCharaMake,
    0,
    Ov005_RunKeyboardScene,
    Ov014_InitCharaMake,
};
