#include "../game/ov007_core.h"

/* A: attack, B: close, X: position, Y: reflection, left and right: kind, with SELECT: monster, up
 * and down: size. */
int Ov007_ReadMenuKeys(EffectMenu *menu) {
    int isNewMonster;
    int isChanged = 0;              /* and the number of monsters, while it counts them */

    isNewMonster = isChanged;
    u32 pressed = gKeys.pressed;
    u32 held = gKeys.held;
    u32 repeated = gKeys.repeatedFast;

    if (pressed & KEY_B) {
        Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) | FLAG_CLOSE);
        return 1;
    }
    if (pressed & KEY_A) {
        Ov007_StartAttack(&gOv007_View, menu->attack, menu->size, menu->position,
            menu->isReflected);
        PLAY_SOUND(Ov007_GetAttackSound(&gOv007_View, menu->attack, menu->size));
    } else if (pressed & KEY_X) {
        menu->position++;
        if (menu->position >= POSITIONS) {
            menu->position = 0;
        }
        Ov007_SetPosition(&gOv007_View, menu->position);
        isChanged = 1;
    } else if (pressed & KEY_Y) {
        menu->isReflected = 1 - menu->isReflected;
        isChanged = 1;
    } else if ((held & KEY_SELECT) && (repeated & (KEY_LEFT | KEY_RIGHT))) {
        CardMonster *monster = gCardModels.entries;

        for (;;) {
            if (monster->id < 0) {
                break;
            }
            monster++;
            isChanged++;
        }
        if (repeated & KEY_LEFT) {
            if (--menu->monster < 0) {
                menu->monster = isChanged - 1;
            }
        } else if (repeated & KEY_RIGHT) {
            if (++menu->monster >= isChanged) {
                menu->monster = 0;
            }
        }
        isChanged = 1;
        isNewMonster = 1;
    } else if (repeated & (KEY_LEFT | KEY_RIGHT | KEY_UP | KEY_DOWN)) {
        if (repeated & KEY_LEFT) {
            if (--menu->attack < 0) {
                menu->attack = ATTACKS - 1;
            }
        } else if (repeated & KEY_RIGHT) {
            if (++menu->attack >= ATTACKS) {
                menu->attack = 0;
            }
        } else if (repeated & KEY_UP) {
            if (--menu->size < 0) {
                menu->size = SIZES - 1;
            }
        } else if (repeated & KEY_DOWN) {
            if (++menu->size >= SIZES) {
                menu->size = 0;
            }
        }
        isChanged = 1;
    }
    if (isChanged) {
        Ov007_WriteMenuText(menu);
    }
    if (isNewMonster) {
        Ov007_SetMonster(&gOv007_View, gCardModels.entries[menu->monster].id);
    }
    return 0;
}
