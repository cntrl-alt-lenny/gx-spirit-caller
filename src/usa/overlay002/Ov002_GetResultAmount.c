#include "game/ov002_rewards.h"

extern int gSharedState[];
extern int data_ov002_022d008c[];
extern unsigned int gSave[];
#include "../game/save_player.h"
extern int gOv002_DuelScene[];
extern unsigned int Duel_GetBaseResultAmount(int i);
extern int Link_GetKind(void);
extern int Ov002_IsNewDuelBonus(int bonus);
extern int Ov002_CalculateDuelBonus(int bonus);

int Ov002_GetResultAmount(Ov002Rewards *p, int kind) {
    int value;
    int sum;
    int i;

    switch (kind) {
    case RESULT_PLAYER_EXP:
        if (gSharedState[0x2eb] >= 0 && Link_GetKind() != 0) {
            return 0;
        }
        if (data_ov002_022d008c[0x340] == 1 && data_ov002_022d008c[0x341] != 3) {
            value = Duel_GetBaseResultAmount(gSharedState[0x2e9]);
            if (((gSave[0x299] & 0x1f00000) >> 20) == 4) {
                return value * (data_0210586c->spiritStates[3].level * 4 + 102) / 100;
            }
            return value;
        }
        return 0;
    case 11:
        if (data_ov002_022d008c[0x340] == 1 && data_ov002_022d008c[0x341] != 3) {
            return Duel_GetBaseResultAmount(gSharedState[0x2e9]);
        }
        return 0;
    case RESULT_SPIRIT_EXP:
        if (gSharedState[0x2eb] >= 0 && Link_GetKind() != 0) {
            return 0;
        }
        if (gOv002_DuelScene[0x33] == 0) {
            return 0;
        }
        if (data_ov002_022d008c[0x340] == 1 && data_ov002_022d008c[0x341] != 3) {
            value = Duel_GetBaseResultAmount(gSharedState[0x2e9]);
            return value / 10;
        }
        return 0;
    case 3:
        return 0;
    case 4:
        if (data_ov002_022d008c[0x341] != 3) {
            return 0;
        }
        return gSharedState[0x2e9] * 150;
    case 6:
        if (data_ov002_022d008c[0x340] != 3) {
            return 0;
        }
        value = Duel_GetBaseResultAmount(gSharedState[0x2e9]);
        return value / 2;
    case 10: {
        unsigned int j;
        int total;
        total = 0;
        for (j = 0; j < p->levelsGained; j++) {
            if (Link_GetKind() == 2 && gSharedState[0x2eb] < 0) {
                value = data_0210586c->wifiLevel;
            } else {
                value = data_0210586c->level;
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
        if (((gSave[0x299] & 0x1f00000) >> 20) != 1) {
            return p->total;
        }
        return p->total * (data_0210586c->spiritStates[0].level * 4 + 102) / 100;
    default:
        return Ov002_CalculateDuelBonus(kind - 4);
    }
}
