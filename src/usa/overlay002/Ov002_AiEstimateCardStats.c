#include "../game/ov002_battle.h"
#include "game/ov002_core.h"
#include "game/card_ids.h"

enum { CARD_ID, TYPE, ATTRIBUTE, LEVEL = 4, ATTACK, DEFENCE };

extern unsigned int Card_GetLevel(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);

/* For a hidden card without flag 8, use its level and fixed estimates. */
void Ov002_AiEstimateCardStats(int player, int slot, int *stats) {
    u32 id;
    if (SLOT(player, slot).faceUp == 0) {
        id = SLOT(player, slot).card.id;
        if ((SLOT(player, slot).flags >> 8) & 1) {
            SLOT(player, slot).faceUp = 1;
            Ov002_ComputeCardStats(player, slot, (Ov002CardStats *)stats);
            SLOT(player, slot).faceUp = 0;
            return;
        }
        stats[LEVEL] = Card_GetLevel(id);
        if (DUEL.players[(1 - player) & 1].lifePoints < 1000 ||
                Ov002_CountActiveCardsOf(player, ROBBIN_GOBLIN, -1)) {
            if (stats[LEVEL] <= 4) {
                stats[ATTACK] = 1300;
                stats[DEFENCE] = 2000;
            } else {
                stats[ATTACK] = 1700;
                stats[DEFENCE] = 2400;
            }
        } else {
            if (stats[LEVEL] <= 4) {
                stats[ATTACK] = 1200;
                stats[DEFENCE] = 1000;
            } else {
                stats[ATTACK] = 2100;
                stats[DEFENCE] = 1800;
            }
        }
        stats[ATTRIBUTE] = 0;
        stats[TYPE] = 0;
        stats[CARD_ID] = 0;
    } else {
        Ov002_ComputeCardStats(player, slot, (Ov002CardStats *)stats);
    }
}
