#include "ov004_wifi.h"

typedef struct {
    u8 index[14];
} IndexTable;

extern const IndexTable gOv004_SlotSettingsItemCursors;
extern const UiRect gOv004_SlotSettingsCursorRects[];
extern const UiRectColumn gOv004_SlotSettingsCursorTop[];
extern const UiRectColumn gOv004_SlotSettingsCursorRight[];

void Ov004_ShowSlotSettingsCursor(void) {
    IndexTable table = gOv004_SlotSettingsItemCursors;
    UiRect rect;
    int index = table.index[gOv004_SlotSettingsItem];

    if (index >= 3) {
        Ov004_ShowRowCursor(3, gOv004_SlotSettingsCursorRects[index].left,
                            gOv004_SlotSettingsCursorRight[index][0],
                            gOv004_SlotSettingsCursorTop[index][0]);
        return;
    }
    rect = gOv004_SlotSettingsCursorRects[index];
    rect.top += 0x1d * gOv004_SlotSettingsRow;
    Ov004_ShowRowCursor(1, rect.left, rect.right, rect.top);
}
