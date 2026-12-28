#include "../game/ov015_core.h"

/* The steps of the scene; Ov015_RunMailScene runs them. */
SceneStep gOv015_MailSteps[] = {
    Ov015_StartMail,
    Ov015_LoadMailGraphics,
    Ov015_FadeMailIn,
    Ov015_UpdateMail,
    Ov015_FadeMailOut,
    Ov015_FinishMail,
    0,
};
