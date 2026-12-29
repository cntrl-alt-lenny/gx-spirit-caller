#include "../game/ov002_view.h"
#include "../game/scene2d.h"
#include "../game/ov002_turn_view.h"
#include "../game/save.h"
#include "../game/ov002_rewards.h"

extern unsigned int Duel_GetBaseResultAmount(int i);
extern int Link_GetKind(void);

int Ov002_GetResultAmount(Ov002Rewards *p, int kind) {
    int value;
    int sum;
    int i;

    switch (kind) {
    case RESULT_PLAYER_EXP:
        if (gSharedState.opponentFriend >= 0 && Link_GetKind() != 0) {
            return 0;
        }
        if (data_ov002_022d008c.winner == 1 && data_ov002_022d008c.duelKind != 3) {
            value = Duel_GetBaseResultAmount(gSharedState.opponentLevel);
            if (((gSave.looks & 0x1f00000) >> 20) == 4) {
                return value * (gSave.spiritStates[3].level * 4 + 102) / 100;
            }
            return value;
        }
        return 0;
    case 11:
        if (data_ov002_022d008c.winner == 1 && data_ov002_022d008c.duelKind != 3) {
            return Duel_GetBaseResultAmount(gSharedState.opponentLevel);
        }
        return 0;
    case RESULT_SPIRIT_EXP:
        if (gSharedState.opponentFriend >= 0 && Link_GetKind() != 0) {
            return 0;
        }
        if (gOv002_DuelScene.usedSpiritCard == 0) {
            return 0;
        }
        if (data_ov002_022d008c.winner == 1 && data_ov002_022d008c.duelKind != 3) {
            value = Duel_GetBaseResultAmount(gSharedState.opponentLevel);
            return value / 10;
        }
        return 0;
    case 3:
        return 0;
    case 4:
        if (data_ov002_022d008c.duelKind != 3) {
            return 0;
        }
        return gSharedState.opponentLevel * 150;
    case 6:
        if (data_ov002_022d008c.winner != 3) {
            return 0;
        }
        value = Duel_GetBaseResultAmount(gSharedState.opponentLevel);
        return value / 2;
    case 10: {
        unsigned int j;
        int total;
        total = 0;
        for (j = 0; j < p->levelsGained; j++) {
            if (Link_GetKind() == 2 && gSharedState.opponentFriend < 0) {
                value = gSave.wifiLevel;
            } else {
                value = gSave.level;
            }
            total += value - j;
        }
        return total * 100;
    }
    case RESULT_NEW_BONUSES:
        sum = 0;
        for (i = 0; i < p->rowCount; i++) {
            if (Ov002_IsNewDuelBonus(p->rows[i] - 4)) {
                sum++;
            }
        }
        return sum * 50;
    case RESULT_POINTS:
        if (((gSave.looks & 0x1f00000) >> 20) != 1) {
            return p->total;
        }
        return p->total * (gSave.spiritStates[0].level * 4 + 102) / 100;
    default:
        return Ov002_CalculateDuelBonus(kind - 4);
    }
}
