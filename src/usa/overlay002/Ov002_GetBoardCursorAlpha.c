#include "../game/ov002_markers.h"

int Ov002_GetBoardCursorAlpha(Ov002BoardMarkers *self) {
    int preview;
    int distance;

    if (self->cursor.visible != 0) {
        preview = self->previewTicks;
        if ((preview & 4) == 0) {
            if (preview != 0) {
                return 0;
            }
            distance = (self->tick & 0x1f) - 8;
            if (distance < 0) {
                distance = -distance;
            }
            distance <<= 5;
            if (distance >= 0x100) {
                distance = 0x100;
            }
            return 0x100 - distance;
        }
    }
    return -1;
}
