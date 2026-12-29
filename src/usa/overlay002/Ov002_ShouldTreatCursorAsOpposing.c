#include "../game/ov002_duel_info.h"
#include "../game/ov002_markers.h"
#include "../game/ov002_slot_stats.h"

int Ov002_ShouldTreatCursorAsOpposing(Ov002BoardMarkers *self) {
    int opposing = (self->cursor.player == (gOv002_DuelInfo.localPlayer ^ 1));

    if (Ov002_GetRawCardIdAt(self->cursor.player, self->cursor.area, self->cursor.index) != 0) {
        if (self->cursor.player == gOv002_DuelInfo.localPlayer ||
                Ov002_IsCardVisible(self->cursor.player, self->cursor.area,
                self->cursor.index) != 0) {
            Ov002CardWord *card = Ov002_GetCardWord(self->cursor.player, self->cursor.area,
                    self->cursor.index);
            opposing = ((gOv002_DuelInfo.localPlayer ^ 1) == card->player);
        }
    }
    return opposing;
}
