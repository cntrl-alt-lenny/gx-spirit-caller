#include "../game/scene2d.h"

extern int Save_Read(void);
extern int Scene_DrawConfirmHint(void);

int Scene_RunLoad(void) {
    if (gKeys.pressed & KEY_START) {
        Save_Read();
        return 1;
    }
    if (gKeys.pressed & 0x2f07) {
        return 1;
    }
    Scene_DrawConfirmHint();
    return 0;
}
