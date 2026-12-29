#include "../../game/ov002_screen.h"

int (*gOv002_DuelSceneSteps[])(void) = {
    Ov002_InitDuelGraphics,
    Ov002_StartDuelScene,
    Ov002_RunDuelFrame,
    Ov002_FinishDuelScene,
    0,
};
