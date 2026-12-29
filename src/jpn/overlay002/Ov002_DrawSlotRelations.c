#include "game/ov002_position.h"
#include "../game/scene2d.h"
#include "../game/ov002_oam.h"
struct Ov002BoardEntries;
#include "../game/ov002_markers.h"
#include <nnsys/g2d.h>

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { u32 attr; u16 tile; u16 pad; Ov002Point pos; } SlotRelationSprite;

extern void Ov002_BuildSlotRelations(int player, int slot, u16 *out);
extern void Ov002_GetBoardPosition(Ov002Point *out, struct Ov002BoardEntries *board, int player, int area, int index);

void Ov002_DrawSlotRelations(Ov002BoardMarkers *self) {
    int player, slot;
    int relation;
    char *row;
    Ov002Point pos;
    SlotRelationSprite sprite;

    if (self->cursor.area > FIELD_SLOT) {
        return;
    }
    if (self->relations[0][0] == 0xffff) {
        Ov002_BuildSlotRelations(self->cursor.player, self->cursor.area,
                self->relations[0]);
    }
    row = (char *)self;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            relation = ((Ov002BoardMarkers *)row)->relations[0][slot];
            if ((relation & 0x100) > 0) {
                if (gSharedState.frame & 8) {
                    relation = 6;
                } else {
                    relation &= 0xff;
                }
            }
            if (relation != 0) {
                Ov002_GetBoardPosition(&pos, &self->entries, player, slot, 0);
                int tile = (relation - 1) * 0x100 + 0xb280;
                sprite.pos.x = pos.x;
                sprite.attr = (((pos.x - 8) & 0x1ff) << 16) | (((pos.y - 8) & 0xff) | 0x40002000);
                sprite.tile = (tile / 128) | 0x1400;
                sprite.pos.y = pos.y;
                NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &sprite, 1);
            }
        }
        row += sizeof(self->relations[0]);
    }
}
