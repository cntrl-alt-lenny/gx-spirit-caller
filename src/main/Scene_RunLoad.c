#include "game/save_io.h"
#include "game/scene.h"
#include "game/scene2d.h"

int Scene_RunLoad(void) {
    if (gKeys.pressed & KEY_START) {
        Save_Read();
        return 1;
    }
    if (gKeys.pressed & CONFIRM_LEAVE_KEYS) {
        return 1;
    }
    Scene_DrawConfirmHint();
    return 0;
}
