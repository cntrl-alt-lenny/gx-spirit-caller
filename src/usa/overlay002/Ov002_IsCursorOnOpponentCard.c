#include "../game/ov002_markers.h"

extern struct { char _pad0[4]; int player; } gOv002_DuelInfo;
extern int Ov002_GetRawCardIdAt(int player, int area, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);
extern void *Ov002_GetCardWord(int player, int area, int index);

int Ov002_IsCursorOnOpponentCard(Ov002BoardMarkers *self) {
    int opposing = (self->cursor.player == (gOv002_DuelInfo.player ^ 1));

    if (Ov002_GetRawCardIdAt(self->cursor.player, self->cursor.area, self->cursor.index) != 0) {
        if (self->cursor.player == gOv002_DuelInfo.player ||
                Ov002_IsCardVisible(self->cursor.player, self->cursor.area,
                self->cursor.index) != 0) {
            Ov002CardWord *card = Ov002_GetCardWord(self->cursor.player, self->cursor.area,
                    self->cursor.index);
            opposing = ((gOv002_DuelInfo.player ^ 1) == card->player);
        }
    }
    return opposing;
}
