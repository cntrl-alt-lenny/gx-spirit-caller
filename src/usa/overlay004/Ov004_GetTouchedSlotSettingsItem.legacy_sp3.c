#include "ov004_wifi.h"

extern const UiRect gOv004_SlotSettingsButtons[3];     /* the buttons around the list */

/* The item touched with the stylus. */
int Ov004_GetTouchedSlotSettingsItem(void) {
    UiArea area;
    int line;
    int i;

    if (!Ov004_IsRectTouched(&gOv004_WholeScreen)) {
        return SLOT_ITEM_NONE;
    }
    line = FX_DivS32(gOv004_SlotSettingsScroll, SLOT_ROW_HEIGHT);
    area = gOv004_SlotSettingsItemArea;
    for (i = 0; i < SLOT_ROWS; i++) {
        if (line != 2 && line != 6) {
            if (Ov004_IsAreaTouched(&area)) {
                return gOv004_SlotSettingsLineItems.values[line];
            }
        }
        area.y += SLOT_ROW_HEIGHT;
        line++;
    }
    line = FX_DivS32(gOv004_SlotSettingsScroll, SLOT_ROW_HEIGHT);
    for (i = 0; i < SLOT_ROWS; i++) {
        if (line == 2) {
            area = gOv004_SlotSettingsYesArea;
            area.y += i * SLOT_ROW_HEIGHT;
            if (Ov004_IsAreaTouched(&area)) {
                return SLOT_ITEM_AUTO_ADDRESS;
            }
            area = gOv004_SlotSettingsNoArea;
            area.y += i * SLOT_ROW_HEIGHT;
            if (Ov004_IsAreaTouched(&area)) {
                return SLOT_ITEM_AUTO_ADDRESS + 1;
            }
            break;
        }
        line++;
    }
    line = FX_DivS32(gOv004_SlotSettingsScroll, SLOT_ROW_HEIGHT);
    for (i = 0; i < SLOT_ROWS; i++) {
        if (line == 6) {
            area = gOv004_SlotSettingsYesArea;
            area.y += i * SLOT_ROW_HEIGHT;
            if (Ov004_IsAreaTouched(&area)) {
                return SLOT_ITEM_AUTO_DNS;
            }
            area = gOv004_SlotSettingsNoArea;
            area.y += i * SLOT_ROW_HEIGHT;
            if (Ov004_IsAreaTouched(&area)) {
                return SLOT_ITEM_AUTO_DNS + 1;
            }
            break;
        }
        line++;
    }
    for (i = 0; i < 3; i++) {
        if (Ov004_IsRectTouched(&gOv004_SlotSettingsButtons[i])) {
            return SLOT_ITEM_TOP_BUTTON + i;
        }
    }
    return SLOT_ITEM_NONE;
}
