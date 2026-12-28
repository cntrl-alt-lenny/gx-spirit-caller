#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);
extern int Ov002_GetSlotController(int player, int slot, int keptOnly);
extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *, int, int);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_FitsSlotEquipTarget(Ov002Effect *effect, int player, int slot);

int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback) {
    int bestSlot = -1;
    int bestScore = -1;
    int i;
    int score;

    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (i == exclude) {
            continue;
        }
        if (!DUEL.players[player & 1].slots[i].card.id) {
            continue;
        }
        if (!DUEL.players[player & 1].slots[i].faceUp) {
            continue;
        }
        if (!Ov002_FitsSlotEquipTarget(effect, player, i)) {
            continue;
        }
        score = Ov002_GetSlotAttack(player, i);
        if (player != Ov002_GetSlotController(player, i, 1)) {
            continue;
        }
        if (!Ov002_PassesAttackRestrictions(player, i, 1)) {
            continue;
        }
        switch (effect->id) {
        case SHOOTING_STAR_BOW_CEAL:
            score -= 1000;
            if (score < 1000) {
                score = -1;
            }
            break;
        case TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE:
        case RING_OF_MAGNETISM:
            score -= 500;
            if (score < 1500) {
                score = -1;
            }
            break;
        case NECKLACE_OF_COMMAND:
            score = 0x10000 - score;
            break;
        case SNATCH_STEAL:
            if (!Ov002_CanChangeControl(player, i, effect->id)) {
                score = -1;
            }
            break;
        case 0x143a:
            if (Ov002_GetSlotCardId(player, i) != 0x1439) {
                score = -1;
            }
            score += 1000;
            break;
        }
        if (Ov002_IsSlotUnaffectedByEffect(effect, player, i)) {
            score = -1;
        }
        switch (Ov002_GetSlotCardId(player, i)) {
        case RED_EYES_B_DRAGON:
        case ZOA:
            if (effect->id == METALMORPH) {
                return i;
            }
            break;
        case MAHA_VAILO:
        case 0x186b:
        case 0x186c:
            score += 500;
            break;
        case GEARFRIED_THE_IRON_KNIGHT:
            switch (effect->id) {
            case FUSION_SWORD_MURASAME_BLADE:
                break;
            case BLAST_WITH_CHAIN:
                score += 500;
                break;
            default:
                score = -1;
                break;
            }
            break;
        case SPIRIT_REAPER:
            score = -1;
            break;
        }
        if (Card_GetType(effect->id) != CARD_TYPE_TRAP) {
            if (Ov002_CountEnabledSlotLinksById(player, i, ROD_OF_SILENCE_KAY_EST)) {
                score = -1;
            }
        }
        if (bestScore < score) {
            bestScore = score;
            bestSlot = i;
        }
    }
    if (allowFallback && bestSlot == -1) {
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if (i == exclude) {
                continue;
            }
            if (!DUEL.players[player & 1].slots[i].card.id) {
                continue;
            }
            if (!DUEL.players[player & 1].slots[i].faceUp) {
                continue;
            }
            if (Ov002_FitsSlotEquipTarget(effect, player, i)) {
                return i;
            }
        }
    }
    return bestSlot;
}
