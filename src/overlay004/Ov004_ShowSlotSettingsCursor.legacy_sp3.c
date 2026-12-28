#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

const UiRect gOv004_SlotSettingsCursorRects[] = {
    { 200, 49, 224, 77 },
    { 188, 49, 224, 77 },
    { 139, 49, 175, 77 },
    { 130, 24, 238, 44 },
    { 130, 169, 238, 189 },
    { 2, 169, 110, 189 },
};

void Ov004_ShowSlotSettingsCursor(void) {
    UiCursorIndices table = gOv004_SlotSettingsItemCursors.items;
    UiRect rect;
    int index = table.index[gOv004_SlotSettingsItem];

    if (index >= 3) {
        Ov004_ShowRowCursor(3, gOv004_SlotSettingsCursorRects[index].left,
                            gOv004_SlotSettingsCursorRects[index].right,
                            gOv004_SlotSettingsCursorRects[index].top);
        return;
    }
    rect = gOv004_SlotSettingsCursorRects[index];
    rect.top += 0x1d * gOv004_SlotSettingsRow;
    Ov004_ShowRowCursor(1, rect.left, rect.right, rect.top);
}
