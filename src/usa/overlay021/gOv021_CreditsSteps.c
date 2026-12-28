#include "../game/ov021_core.h"

/* The steps of the credits by their STEP_ number; Ov021_RunCreditsScene calls them. */
Ov021Step gOv021_CreditsSteps[6] = {
    Ov021_LoadTexts,
    Ov021_FreeTexts,
    Ov021_StartCredits,
    Ov021_FinishCredits,
    Ov021_RunCredits,
    0,
};
