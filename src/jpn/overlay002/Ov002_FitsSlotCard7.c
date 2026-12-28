#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern char gOv002_Duel_SlotActive[];
extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_FitsSlotCard7(Ov002Effect *effect, int player, int slot) {
    int row = (player & 1) * (int)sizeof(Ov002Player);
    u16 *faceUp = (u16 *)(gOv002_Duel_SlotActive + row + slot * (int)sizeof(Ov002Slot));

    if (*faceUp != 0) {
        return effect->id == Ov002_GetSlotCardId(player, slot);
    }
    return 0;
}
