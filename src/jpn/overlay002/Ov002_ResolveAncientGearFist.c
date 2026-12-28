#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);

/* Destroy each card of the last battle that is not the equipped monster, if the same copy is still
 * in its slot. */
int Ov002_ResolveAncientGearFist(Ov002Effect *effect) {
    Ov002BattleCard *turnCard = &gOv002_BattleSides[TURN.turnPlayer];
    Ov002BattleCard *otherCard = &gOv002_BattleSides[1 - TURN.turnPlayer];
    int equippedSlot = Ov002_GetEquippedSlot(effect->player, effect->slot);

    if (BATTLE.direct != 0) {
        return 0;
    }
    if (equippedSlot != (u16)((u8)turnCard->player | ((u8)turnCard->slot << 8))) {
        Ov002Slot *slot = &SLOT(turnCard->player, turnCard->slot);

        if (turnCard->packed == COPY(slot->card)) {
            Ov002_DestroySlot(effect, turnCard->player, turnCard->slot);
        }
    }
    if (equippedSlot != (u16)((u8)otherCard->player | ((u8)otherCard->slot << 8))) {
        Ov002Slot *slot = &SLOT(otherCard->player, otherCard->slot);

        if (otherCard->packed == COPY(slot->card)) {
            Ov002_DestroySlot(effect, otherCard->player, otherCard->slot);
        }
    }
    return 0;
}
