#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_GetEquippedSlot(int player, int slot);

int Ov002_CanActivateAgainstOtherCombatant(Ov002Effect *effect) {
    int side = DUEL.turnPlayer;
    Ov002BattleCard *turnCard = &gOv002_BattleSides[side];
    Ov002BattleCard *otherCard = &gOv002_BattleSides[1 - side];
    int equippedSlot = Ov002_GetEquippedSlot(effect->player, effect->slot);

    if (BATTLE.direct) {
        return 0;
    }
    if (equippedSlot != (unsigned short)((unsigned char)turnCard->player |
            ((unsigned char)turnCard->slot << 8))) {
        Ov002Slot *s = &DUEL.players[turnCard->player & 1].slots[turnCard->slot];
        if (turnCard->packed == COPY(s->card)) {
            return 1;
        }
    }
    if (equippedSlot != (unsigned short)((unsigned char)otherCard->player |
            ((unsigned char)otherCard->slot << 8))) {
        Ov002Slot *s = &DUEL.players[otherCard->player & 1].slots[otherCard->slot];
        if (otherCard->packed == COPY(s->card)) {
            return 1;
        }
    }
    return 0;
}
