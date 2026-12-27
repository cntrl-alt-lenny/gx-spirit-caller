#include "../game/ov002_markers.h"

extern struct { char _pad0[4]; int player; } data_ov002_022cd65c;
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int func_ov002_021c97ac(int player, int area, int index);
extern Ov002CardWord *Ov002_GetCardWord(int player, int area, int index);

int Ov002_IsCursorOnOpponentCard(Ov002BoardMarkers *self) {
    int opposing = (self->cursor.player == (data_ov002_022cd65c.player ^ 1));

    if (Ov002_GetRawCardIdAt(self->cursor.player, self->cursor.area, self->cursor.index) != 0) {
        if (self->cursor.player == data_ov002_022cd65c.player ||
                func_ov002_021c97ac(self->cursor.player, self->cursor.area,
                self->cursor.index) != 0) {
            Ov002CardWord *card = Ov002_GetCardWord(self->cursor.player, self->cursor.area,
                    self->cursor.index);
            opposing = ((data_ov002_022cd65c.player ^ 1) == card->player);
        }
    }
    return opposing;
}
