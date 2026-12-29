#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"

/* Needs cards 0x15ca, 0x15cb and 0x15cc face up. Returns 2 if the opponent holds cards, else 1. */
int Ov002_CanActivateWithThreeSpecificCards(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CountFaceUpCardsOf(effect->player, 0x15ca) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, 0x15cb) == 0) {
        return 0;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, 0x15cc) == 0) {
        return 0;
    }
    if (gOv002_Duel.players[(1 - effect->player) & 1].handCount != 0) {
        return 2;
    }
    return 1;
}
