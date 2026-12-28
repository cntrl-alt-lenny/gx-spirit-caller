#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_AiPredictRemovalByEffect(int player, int source, int target) {
    int result;

    switch (Ov002_GetSlotCardId(player, source)) {
    case SASUKE_SAMURAI:
    case 0x15e0:
    case MYSTIC_SWORDSMAN_LV2:
    case MYSTIC_SWORDSMAN_LV4:
    case MYSTIC_SWORDSMAN_LV6:
    case SASUKE_SAMURAI_4:
        result = 0;
        if (DUEL.players[(1 - player) & 1].slots[target].faceUp != 0) {
            return result;
        }
        if (DUEL.players[(1 - player) & 1].slots[target].battlePosition != 0) {
            result = 1;
        }
        return result;
    case NINJA_GRANDMASTER_SASUKE:
        result = 0;
        if (DUEL.players[(1 - player) & 1].slots[target].faceUp == 0) {
            return result;
        }
        if (DUEL.players[(1 - player) & 1].slots[target].battlePosition != 0) {
            result = 1;
        }
        return result;
    case 0x1963:
        result = 0;
        if (DUEL.players[(1 - player) & 1].slots[target].faceUp == 0) {
            return result;
        }
        if (CACHED_LEVEL(1 - player, target) <= 3) {
            result = 1;
        }
        return result;
    case 0x1752:
        result = 0;
        if (DUEL.players[(1 - player) & 1].slots[target].battlePosition == 0) {
            return result;
        }
        if (CACHED_DEFENCE(1 - player, target) >= 2000) {
            result = 1;
        }
        return result;
    case DRILLROID:
        return DUEL.players[(1 - player) & 1].slots[target].battlePosition;
    case 0x19c2:
        result = 0;
        if (DUEL.players[(1 - player) & 1].slots[target].faceUp == 0) {
            return result;
        }
        if ((gOv002_AiCachedFlags[1 - player][target].value & DUEL.players[player &
                1].slots[source].counter) != 0) {
            result = 1;
        }
        return result;
    }
    return 0;
}
