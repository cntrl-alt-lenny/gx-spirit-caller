#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_IsNormalSummonAllowed(int player);
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountTributesForSummon(int player, int cardId, int checkNeededCard);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CountSlotMatches(int player, int cardId);
extern int Ov002_AiHasCardInHandOrField(int player, int cardId);
extern int Ov002_CountTributableMonstersExcept(int self, int excludeKey);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_StartSelectedSummon(int normalOrSet, int special, int options);

int Ov002_AiTryPriorityNormalSummon(int player) {
    unsigned int i;
    int id, shouldSummon;
    Ov002CardWord *card;
    int opponent;

    if (Ov002_IsNormalSummonAllowed(player) == 0) {
        return 0;
    }
    i = 0;
    if (i < DUEL.players[player & 1].handCount) {
        opponent = 1 - player;
        card = DUEL.players[player & 1].hand;
        do {
            id = card->id;
            if (Ov002_GetNormalSummonOrSetMask(player, COPY_AT(card)) & NORMAL_SUMMON_MASK) {
                shouldSummon = 0;
                switch (id) {
                case OBELISK_THE_TORMENTOR:
                case SLIFER_THE_SKY_DRAGON:
                case THE_WINGED_DRAGON_OF_RA:
                case VICTORY_DRAGON:
                case 0x1b2e:
                case 0x1b2f:
                    shouldSummon = 1;
                    break;
                case SWIFT_GAIA_THE_FIERCE_KNIGHT:
                    if (DUEL.players[player & 1].handCount == 1) {
                        shouldSummon = 1;
                    }
                    break;
                case GILFORD_THE_LIGHTNING:
                    if (Ov002_CountMonsters(opponent) != 0 && Ov002_CountTributesForSummon(player,
                            id, 1) >= 3) {
                        shouldSummon = 1;
                    } else {
                        shouldSummon = 0;
                    }
                    break;
                case MOISTURE_CREATURE:
                    if (Ov002_CountSpellsAndTraps(opponent) != 0 &&
                            Ov002_CountTributesForSummon(player, id, 1) >= 3) {
                        shouldSummon = 1;
                    } else {
                        shouldSummon = 0;
                    }
                    break;
                case DARK_DREADROUTE:
                    shouldSummon = Ov002_CountSlotMatches(player, id) == 0;
                    break;
                case PROTO_CYBER_DRAGON:
                    if (Ov002_CountSlotMatches(player, THE_LIGHT_HEX_SEALED_FUSION) != 0 ||
                            (Ov002_AiHasCardInHandOrField(player, CYBER_DRAGON) != 0 &&
                            (Ov002_AiHasCardInHandOrField(player, POLYMERIZATION) != 0 ||
                            Ov002_AiHasCardInHandOrField(player, POWER_BOND) != 0))) {
                        shouldSummon = 1;
                    } else {
                        shouldSummon = 0;
                    }
                    break;
                case THE_LIGHT_HEX_SEALED_FUSION:
                    if (Ov002_CountSlotMatches(player, THE_LIGHT_HEX_SEALED_FUSION) != 0 ||
                            Ov002_CountSlotMatches(player, CYBER_DRAGON) != 0) {
                        shouldSummon = 1;
                    } else {
                        shouldSummon = 0;
                    }
                    break;
                case HAND_OF_NEPHTHYS:
                    if (Ov002_CountTributableMonstersExcept(player, -1) != 0 &&
                            Ov002_CountListableCards(player, id, 0) != 0) {
                        shouldSummon = 1;
                    } else {
                        shouldSummon = 0;
                    }
                    break;
                }
                if (shouldSummon != 0) {
                    DUEL.selectionPlayer = player;
                    DUEL.selectedPlayer = player;
                    {
                        Ov002CardWord *selected = DUEL.players[player & 1].hand;
                        int copy = COPY(selected[i]);
                        DUEL.selectedCopy = copy;
                    }
                    Ov002_StartSelectedSummon(1, 0, 1);
                    return 1;
                }
            }
            card++;
            i++;
        } while (i < DUEL.players[player & 1].handCount);
    }
    return 0;
}
