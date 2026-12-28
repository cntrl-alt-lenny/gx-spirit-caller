#include "../game/ov002_effect_steps.h"
#include "game/ov002_core.h"

extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern void Ov002_RequestNumber(int player, int effectId, int amount);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

/* Targets the first fitting monster, then asks how many hundreds of life points to pay: at
 * most its higher stat, the player's life points less one, and 255 hundreds. targets[2] keeps the
 * amount paid. */
int Ov002_ChooseBarkOfDarkRuler(Ov002Effect *effect) {
    int side, slot;
    Ov002CardStats stats;
    int location, amount, player, limit, hundreds;

    switch (EFFECTS.choiceState) {
    case 0:
        for (side = 0; side < 2; side++) {
            for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                if (Ov002_EffectFitsSlot(effect, side, slot)) {
                    Ov002_AddTarget(effect, side, slot);
                    EFFECTS.choiceState = 10;
                    return 0;
                }
            }
        }
        return 0;
    case 10:
        location = Ov002_GetTargetSlot(effect, 0);
        location = (u16)location;
        Ov002_ComputeCardStats((u8)location, (u8)(location >> 8), &stats);
        amount = stats.attack > stats.defense ? stats.attack : stats.defense;
        player = effect->player;
        limit = DUEL.players[player & 1].lifePoints - 1;
        if (amount >= limit) amount = limit;
        if (amount >= 0xffff) amount = 0xffff;
        hundreds = amount / 100;
        if (hundreds >= 255) hundreds = 255;
        if (hundreds == 0) {
            effect->targets[2] = 0;
            return 1;
        }
        Ov002_RequestNumber(player, effect->id, hundreds);
        EFFECTS.choiceState++;
        return 0;
    case 11:
        amount = DUEL.replyValues[0] * 100;
        Ov002_QueueLoseLifePointsAsCost(effect->player, amount);
        effect->targets[2] = amount;
        return 1;
    }
    return 0;
}
