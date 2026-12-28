#include "../../game/ov005_local.h"

extern int Ov005_InitKeyboard(void);
extern int Ov005_UpdateKeyboard(void);
extern int Ov005_FinishKeyboard(void);

SceneStep gOv005_KeyboardSteps[] = {
    Ov005_InitKeyboard,
    Ov005_UpdateKeyboard,
    Ov005_FinishKeyboard,
    0,
};
