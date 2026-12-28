#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int gOv002_BattleSides_Slot[];      /* gOv002_BattleSides[0].slot */
extern int gOv002_BattleSides_CardCopy[];

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot,
        int toggleFace, int minFlipKind);

/* Turns the monster that this card battled to Defence Position. */
int Ov002_ResolveTurnBattlePartnerToDefence(Ov002Effect *effect) {
    int which;
    if (BATTLE.sides[0].packed == effect->copy) {
        which = 1;
    } else {
        which = 0;
    }
    int player = *(int *)((char *)gOv002_BattleSides + which * sizeof(Ov002BattleCard));
    int slot = *(int *)((char *)gOv002_BattleSides_Slot + which * sizeof(Ov002BattleCard));
    Ov002CardWord *card = &DUEL.players[player & 1].slots[slot].card;
    if (*(int *)((char *)gOv002_BattleSides_CardCopy + which * sizeof(Ov002BattleCard)) ==
            card->index * 2 + card->player) {
        if (DUEL.players[player & 1].slots[slot].battlePosition == 0) {
            Ov002_TryChangePosition(effect, player, slot, 0, 1);
        }
    }
    return 0;
}
