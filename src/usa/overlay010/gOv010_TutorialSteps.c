#include "../game/ov010_core.h"

/* The steps of the scene; Ov010_RunTutorialScene runs them. */
SceneStep gOv010_TutorialSteps[] = {
    Ov010_StartTutorial,
    Ov010_LoadGraphics,
    Ov010_FadeIn,
    Ov010_UpdateScene,
    Ov010_FadeOut,
    Ov010_FinishScene,
    0,
};
