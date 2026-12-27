#include "../game/scene2d.h"

extern int Save_DeleteAll(void);
extern int Scene_DrawConfirmHint(void);

int Scene_RunSaveReset(void) {
    if (gKeys.pressed & KEY_START) {
        Save_DeleteAll();
        return 1;
    }
    if (gKeys.pressed & 0x2f07) {
        return 1;
    }
    Scene_DrawConfirmHint();
    return 0;
}
