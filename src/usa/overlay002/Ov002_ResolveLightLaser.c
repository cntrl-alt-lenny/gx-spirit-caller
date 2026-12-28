#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"

extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags);

/* Unless the attack is direct, asks to remove from play each of the two battling cards that is
 * still in its slot and is not the one the effect's card is equipped to. */
int Ov002_ResolveLightLaser(Ov002Effect *effect) {
    int turnPlayer = TURN.turnPlayer;
    Ov002BattleCard *attacker = &gOv002_BattleSides[turnPlayer];
    Ov002BattleCard *target = &gOv002_BattleSides[1 - turnPlayer];
    int equipped = Ov002_GetEquippedSlot(effect->player, effect->slot);

    if (BATTLE.direct != 0) {
        return 0;
    }
    if (equipped != (u16)((u8)attacker->player | ((u8)attacker->slot << 8))) {
        Ov002Slot *slot = &DUEL.players[attacker->player & 1].slots[attacker->slot];
        if (attacker->packed == COPY(slot->card)) {
            Ov002_RemoveSlotFromPlay(effect, attacker->player, attacker->slot, 0);
        }
    }
    if (equipped != (u16)((u8)target->player | ((u8)target->slot << 8))) {
        Ov002Slot *slot = &DUEL.players[target->player & 1].slots[target->slot];
        if (target->packed == COPY(slot->card)) {
            Ov002_RemoveSlotFromPlay(effect, target->player, target->slot, 0);
        }
    }
    return 0;
}
