struct Ov002BoardEntries;
typedef struct { int x, y; } Point;
#include "../game/ov002_markers.h"

#include <nnsys/g2d.h>

extern int Ov002_IsZoneUsable(int player, int slot);
extern void Ov002_GetBoardPosition(Point *out, struct Ov002BoardEntries *board, int player, int area, int index);
extern char gOv002_BoardOamManager[];

struct ZoneMarker {
    Point out;
    int outX2;
    int outY2;
    int packed;
    short tag;
};

void Ov002_DrawUnusableZones(Ov002BoardMarkers *self) {
    int player, slot;

    if (self->unusable < 0) {
        self->unusable = 0;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < FIELD_SLOT; slot++) {
                if (Ov002_IsZoneUsable(player, slot) == 0) {
                    self->unusable |= 1 << (slot + player * 0x10);
                }
            }
        }
    }
    if (self->unusable == 0) {
        return;
    }
    {
        struct ZoneMarker marker;
        marker.packed = (int)0x80000000;
        marker.tag = 0x4c68;
        for (player = 0; player < 2; player++) {
            for (slot = 0; slot < FIELD_SLOT; slot++) {
                int bit = self->unusable & (1 << (slot + player * 0x10));
                if (bit <= 0) {
                    continue;
                }
                Ov002_GetBoardPosition(&marker.out, &self->entries, player, slot, 0);
                marker.outX2 = marker.out.x;
                marker.outY2 = marker.out.y;
                marker.packed = (marker.packed & 0xfe00ff00) | ((marker.out.y - 0x10) & 0xff) |
                        (unsigned)((marker.out.x - 0x10) << 23) >> 7;
                NNS_G2dEntryOamManagerOam(gOv002_BoardOamManager, &marker.packed, 1);
            }
        }
    }
}
