#include "../../game/ov009_core.h"

extern int Ov009_InitPassword(void);
extern int Ov009_RunPassword(void);
extern int Ov009_FinishPassword(void);

PasswordSteps gOv009_PasswordSteps = {{
    Ov009_InitPassword,
    Ov009_RunPassword,
    Ov009_FinishPassword,
    0,
}};
