#include "../game/ov002_ai.h"
#include "game/ov002_ai_cards.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetDeckLimit(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern int Ov002_CountInGrave(int side, unsigned int id);
extern int Ov002_FindInHandById(int player, int cardId);
extern int Ov002_AiShouldKeepCard(int player, int priority, int id);
extern int Ov002_AiPrefersDiscard(int id, int mode, int includeOptional);
extern int Ov002_AiHasUsableBackRowCopy(int player, int targetId);

int Ov002_AiPickDiscard(int player, Ov002AiFilter filter, int flag, int excludeFallback) {
    int index;
    int highestLevelIndex = -1;
    int nightAssailant = -1;
    int serpent = -1;
    int unlimited = -1;
    int fallback = -1;
    int id;

    index = 0;
    if (index < DUEL.players[player & 1].handCount) {
        do {
            if (!filter(player, HAND, index)) {
                continue;
            }
            id = DUEL.players[player & 1].hand[index].id;
            if ((int)Card_GetLevel(id) > 4 && Card_IsSpecialSummonOnly(id) == 0) {
                if (highestLevelIndex < 0 ||
                        (int)Card_GetLevel(id) > (int)Card_GetLevel(DUEL.players[player &
                        1].hand[highestLevelIndex].id)) {
                    highestLevelIndex = index;
                }
            }
            switch (id) {
            case SINISTER_SERPENT:
                serpent = index;
                break;
            case NIGHT_ASSAILANT:
                nightAssailant = index;
                break;
            case ELEMENTAL_HERO_NECROSHADE:
            case DANDYLION:
            case 0x1aaa:
            case 0x1b2a:
                return index;
            default:
                if (Ov002_AiPrefersDiscard(id, flag, 1)) {
                    return index;
                }
                break;
            }
            if (Ov002_AiShouldKeepCard(player, 1, (u16)id) == 0 && Card_GetDeckLimit(id) == 3) {
                if (unlimited < 0 || Ov002_Random(2)) {
                    unlimited = index;
                }
            } else {
                if (fallback < 0 || Ov002_Random(2)) {
                    fallback = index;
                }
            }
        } while (++index < DUEL.players[player & 1].handCount);
    }
    if (Ov002_FindInHandById(player, MONSTER_REBORN) > -1 || Ov002_FindInHandById(player,
            PREMATURE_BURIAL) > -1 || Ov002_FindInHandById(player, O_OVERSOUL) > -1 ||
            Ov002_AiHasUsableBackRowCopy(player, CALL_OF_THE_HAUNTED)) {
        if (highestLevelIndex >= 0) {
            return highestLevelIndex;
        }
    }
    if (Ov002_CountInGrave(player, NIGHT_ASSAILANT) && DUEL.phase != END_PHASE) {
        if (nightAssailant >= 0) {
            return nightAssailant;
        }
    }
    if (serpent >= 0) {
        return serpent;
    }
    if (unlimited >= 0) {
        return unlimited;
    }
    if (excludeFallback) {
        fallback = -1;
    }
    return fallback;
}
