#include "../game/ov018_core.h"

/* The steps of the title screen; Ov018_RunTitleScene walks through them. */
Ov018Step gOv018_TitleSteps[7] = {
    Ov018_InitTitle,
    Ov018_LoadTitleBackgrounds,
    Ov018_FadeInTitle,
    Ov018_RunTitle,
    Ov018_FadeOutTitle,
    Ov018_FinishTitle,
    0,
};
