#include "game/ov008_core.h"

/* Reads the pen and the keys: left and right move the cursor, A opens the copies page, L orders all
 * copies, R none, X buys and B leaves. Returns LIST_... */
int Ov008_UpdatePackList(void) {
    if (func_0200617c() != 0) {
        if (gOv008_PackList.first + gOv008_PackList.column == gOv008_PackList.selected) {
            if (gOv008_Shop.packs[gOv008_PackList.selected].stock != 0) {
                PLAY_SOUND(SOUND_DECIDE);
                return LIST_OPEN_COPIES;
            } else {
                PLAY_SOUND(SOUND_UNABLE);
                return LIST_NOTHING;
            }
        } else if (gOv008_Shop.backTouched != 0) {
            PLAY_SOUND(SOUND_RETURN);
            return LIST_LEAVE;
        } else if (gOv008_Shop.buyTouched != 0) {
            if (gOv008_CopiesPage.total > data_02104f4c.points) {
                PLAY_SOUND(SOUND_UNABLE);
                return LIST_TOO_EXPENSIVE;
            } else if ((int)gOv008_CopiesPage.total > 0
                    && gOv008_CopiesPage.total <= data_02104f4c.points) {
                PLAY_SOUND(SOUND_DECIDE);
                return LIST_BUY;
            }
        }
    } else if (func_02006194() != 0) {
        Ov008_TouchPackList();
    } else if (data_02104bac.repeated & KEY_RIGHT) {
        int last = gOv008_Shop.packCount > COLUMNS ? COLUMNS - 1 : gOv008_Shop.packCount - 1;

        if (last > gOv008_PackList.column) {
            gOv008_PackList.column = gOv008_PackList.column + 1;
            PLAY_SOUND(SOUND_CURSOR);
        } else if (gOv008_Shop.packCount - COLUMNS > gOv008_PackList.first) {
            gOv008_PackList.first = gOv008_PackList.first + 1;
            Ov008_LoadScrolledPacks(1, 1);
            PLAY_SOUND(SOUND_CURSOR);
        }
    } else if (data_02104bac.repeated & KEY_LEFT) {
        if (gOv008_PackList.column != 0) {
            /* 0xffff, not -1: the original adds that number. */
            gOv008_PackList.column = gOv008_PackList.column + 0xffff;
            PLAY_SOUND(SOUND_CURSOR);
        } else if (gOv008_PackList.first != 0) {
            gOv008_PackList.first = gOv008_PackList.first + 0xffff;
            Ov008_LoadScrolledPacks(1, 0);
            PLAY_SOUND(SOUND_CURSOR);
        }
    } else if (data_02104bac.pressed & KEY_A) {
        gOv008_PackList.selected = gOv008_PackList.first + gOv008_PackList.column;
        if (gOv008_Shop.packs[gOv008_PackList.selected].stock != 0) {
            PLAY_SOUND(SOUND_DECIDE);
            return LIST_OPEN_COPIES;
        } else {
            PLAY_SOUND(SOUND_UNABLE);
        }
    } else if (data_02104bac.pressed & KEY_B) {
        PLAY_SOUND(SOUND_RETURN);
        return LIST_LEAVE;
    } else if (data_02104bac.pressed & KEY_L) {
        if (gOv008_Shop.packs[gOv008_PackList.first + gOv008_PackList.column].stock != 0) {
            Ov008_OrderAll();
            PLAY_SOUND(SOUND_DECIDE);
        } else {
            PLAY_SOUND(SOUND_UNABLE);
        }
    } else if (data_02104bac.pressed & KEY_R) {
        if (gOv008_Shop.packs[gOv008_PackList.first + gOv008_PackList.column].stock != 0) {
            Ov008_OrderNone();
        }
        PLAY_SOUND(SOUND_UNABLE);
    } else if (data_02104bac.pressed & KEY_X) {
        if (gOv008_CopiesPage.total > data_02104f4c.points) {
            PLAY_SOUND(SOUND_UNABLE);
            return LIST_TOO_EXPENSIVE;
        } else if ((int)gOv008_CopiesPage.total > 0
                && gOv008_CopiesPage.total <= data_02104f4c.points) {
            PLAY_SOUND(SOUND_DECIDE);
            return LIST_BUY;
        }
    }
    Ov008_UpdateInfoForPack();
    return LIST_NOTHING;
}
