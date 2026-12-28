#include "game/ov002_areas.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern char gOv002_Duel_SlotActive[];
extern int Ov002_CanTargetSlot(Ov002Effect *effect, int player, int slot);
extern int Card_IsFusion(int id);

int Ov002_FitsSlotDeFusion(Ov002Effect *self, int player, int slot) {
    int row = (player & 1) * (int)sizeof(Ov002Player);
    int col = slot * (int)sizeof(Ov002Slot);
    unsigned int cursor = (unsigned int)((char *)&gOv002_Duel + row);
    int id;
    /* Shift by the slot's byte offset so slots[0] reads the requested slot. */
    cursor += col;
    id = ((Ov002Player *)cursor)->slots[0].card.id;
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    if (*(unsigned short *)(gOv002_Duel_SlotActive + row + col) == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(self, player, slot) == 0) {
        return 0;
    }
    return Card_IsFusion(id) != 0;
}
