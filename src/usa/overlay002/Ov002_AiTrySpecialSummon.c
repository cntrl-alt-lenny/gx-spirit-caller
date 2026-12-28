#include "../game/ov002_duel.h"
#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Card_IsMonster(int id);
extern Ov002CardWord *Ov002_GetListCard(int index);
extern int Ov002_GetCardListCount(void);
extern int Ov002_GetVisibleListCardId(int index);
extern int Ov002_CountSlotMatches(int player, int cardId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountMonstersByFace(int player, int faceUp);
extern int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone);
extern int Ov002_CountMonstersInGrave(int player);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern void Ov002_RunAreaAction(int player, int area, int cardId, int copy);
extern int Ov002_GetSpecialSummonMask(int player, int copy);
extern int Ov002_AiCanPickTributes(int player, int copy, int mode);
extern int Ov002_AiSumMonsterAttack(int viewer, int player);

int Ov002_AiTrySpecialSummon(int player, int allowTributes) {
    unsigned int i;
    int id, useCard;
    Ov002CardWord *entry;
    int opponent;
    Ov002Player *row;

    i = 0;
    if (i < DUEL.players[player & 1].handCount) {
        opponent = 1 - player;
        row = &DUEL.players[player & 1];
        entry = row->hand;
        do {
            id = entry->id;
            if (Card_IsMonster(id)) {
                useCard = 1;
                switch (id) {
                case 0x18b4:
                    useCard = Ov002_CountListableCards(player, id, 0) >= 4;
                    break;
                case LAVA_GOLEM:
                    if (DUEL.players[opponent & 1].lifePoints <= 1000 ||
                            Ov002_CountSpellsAndTrapsWithFilters(player, 0, 1, 0) > 0 ||
                            (Ov002_AiSumMonsterAttack(player, opponent) >= 3000 &&
                            Ov002_CountMonsters(player) == 0)) {
                        useCard = 1;
                    } else {
                        useCard = 0;
                    }
                    break;
                case GILASAURUS:
                    useCard = Ov002_CountMonstersInGrave(opponent) == 0;
                    break;
                case MANGA_RYU_RAN:
                case TOON_MERMAID:
                case TOON_SUMMONED_SKULL:
                case BLUE_EYES_TOON_DRAGON:
                case TOON_DARK_MAGICIAN_GIRL:
                    if (allowTributes && Ov002_AiCanPickTributes(player, COPY_AT(entry), 1)) {
                        useCard = 1;
                    } else {
                        useCard = 0;
                    }
                    break;
                case RED_EYES_DARKNESS_DRAGON:
                    useCard = Ov002_CountInHand(player, INFERNO_FIRE_BLAST) == 0;
                    break;
                case RAVIEL_LORD_OF_PHANTASMS:
                    useCard = Ov002_CountSlotMatches(player, id) == 0;
                    break;
                case 0x1a92:
                    useCard = Ov002_CountMonsters(player) > 0;
                    break;
                }
                if (useCard && Ov002_GetSpecialSummonMask(player, COPY_AT(entry))) {
                    DUEL.selectionPlayer = player;
                    Ov002_RecordSelectedAction(player, HAND, i, 2);
                    DUEL.actionRunning = 1;
                    AI_STATE.predictionReady = 0;
                    return 1;
                }
            }
            entry++;
            i++;
        } while (i < row->handCount);
    }
    if (Ov002_ListCards(player, 0xfffe, EXTRA_DECK)) {
        int extraId;
        int opponent2;
        int j = 0;
        if (Ov002_GetCardListCount() > 0) {
            opponent2 = 1 - player;
            do {
                extraId = Ov002_GetVisibleListCardId(j);
                useCard = 1;
                switch (extraId) {
                case XY_DRAGON_CANNON:
                    useCard = Ov002_CountSpellsAndTrapsWithFilters(opponent2, 1, 0, 1) > 0;
                    break;
                case XZ_TANK_CANNON:
                    useCard = Ov002_CountSpellsAndTrapsWithFilters(opponent2, 0, 1, 1) > 0;
                    break;
                case YZ_TANK_DRAGON:
                    useCard = Ov002_CountMonstersByFace(opponent2, 0) > 0;
                    break;
                }
                if (useCard) {
                    Ov002CardWord *ownerEntry = Ov002_GetListCard(j);
                    Ov002CardWord *indexEntry = Ov002_GetListCard(j);
                    Ov002_RunAreaAction(player, EXTRA_DECK, extraId, ownerEntry->player +
                            (indexEntry->index << 1));
                    return 1;
                }
                j++;
            } while (j < Ov002_GetCardListCount());
        }
    }
    return 0;
}
