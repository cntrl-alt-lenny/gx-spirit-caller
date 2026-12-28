#include "../game/ov022_core.h"

/* The steps of the game over scene; Ov022_RunGameOverScene walks through them. */
Ov022Step gOv022_GameOverSteps[7] = {
    Ov022_InitGameOver,
    Ov022_LoadGameOverGraphics,
    Ov022_FadeInGameOver,
    Ov022_AnimateGameOver,
    Ov022_FadeOutGameOver,
    Ov022_FinishGameOver,
    0,
};
