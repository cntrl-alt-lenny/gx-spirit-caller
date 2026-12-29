#include "../game/ov002_slot_rows.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_counters.h"

int Ov002_IsOwnSpellCounterSource(Ov002Effect *effect, int side, int idx) {
    char *a;
    char *b;

    if (effect->player != side) {
        return 0;
    }
    a = (char *)&gOv002_Duel + (side & 1) * 0x868;
    if (((Ov002Player *)a)->slots[idx].card.id == 0) {
        return 0;
    }
    b = gOv002_Duel_SlotActive + (side & 1) * 0x868;
    if (((Ov002SlotFace *)b)[idx].faceUp == 0) {
        return 0;
    }
    return Ov002_GetSlotSpellCounterCount(side, idx) != 0;
}
