#include "ov004_wifi.h"

extern const u16 gOv004_SlotSettingsMapOffsets[];

void Ov004_DrawSlotSettings(void) {
    int first = FX_DivS32(gOv004_SlotSettingsScroll, 0x1d);
    int index;
    int i;

    Ov004_ClearCanvas(gOv004_SlotSettings->canvas, 0);
    for (index = first, i = 0; i < 5; i++, index++) {
        Ov004_DrawSlotSettingsLine(index, i);
    }
    Ov004_CopyToMap(gOv004_SlotSettings->map + gOv004_SlotSettingsMapOffsets[first], 0, 0x1e, 0x13);
    for (i = 0; i < 5; i++) {
        Ov004_DrawSlotSettingsFrames(first, i);
        first++;
    }
    Ov004_MarkMapDirty();
    Ov004_MarkCanvasDirty(gOv004_SlotSettings->canvas);
    Ov004_PlaceSlotSettingsSprites();
}
