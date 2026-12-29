#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_summon.h"

extern int gOv002_BattleSides_Slot[];      /* BATTLE.sides[0].slot */
extern int gOv002_BattleSides_CardCopy[];

/* Turns the monster that this card battled to Defence Position. */
int Ov002_ResolveTurnBattlePartnerToDefence(Ov002Effect *effect) {
    int which;
    if (BATTLE.sides[0].packed == effect->copy) {
        which = 1;
    } else {
        which = 0;
    }
    int player = BATTLE.sides[which].player;
    int slot = BATTLE.sides[which].slot;
    Ov002CardWord *card = &DUEL.players[player & 1].slots[slot].card;
    if (BATTLE.sides[which].packed ==
            card->index * 2 + card->player) {
        if (DUEL.players[player & 1].slots[slot].battlePosition == 0) {
            Ov002_TryChangePosition(effect, player, slot, 0, 1);
        }
    }
    return 0;
}
