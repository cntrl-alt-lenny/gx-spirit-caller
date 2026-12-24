/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "ov004_wifi_task.h"

extern char gOv004_KeyGameLevel[];
#define ANY_LEVEL_SCORE 50
#define MAX_LEVEL_DIFFERENCE 5
#define BEGINNER_LEVEL 10

#define ABS(n) ((n) >= 0 ? (n) : -(n))

/* How well a candidate fits: 0 for not at all, up to 100 for the same level. */
int Ov004_RateOpponent(int candidate) {
    int level;
    int isAnyLevel;
    int ownLevel;
    int score;

    Ov004_GetWifiTask();
    level = func_02051a3c(candidate, gOv004_KeyGameLevel, 1);
    if (gOv004_Scene.settings[SEARCH_LEVEL] != 0 && level >= ANY_LEVEL) {
        isAnyLevel = 1;
    } else {
        isAnyLevel = 0;
    }
    level %= ANY_LEVEL;
    if (isAnyLevel) {
        return ANY_LEVEL_SCORE;
    }
    ownLevel = data_0210586c->wifiLevel;
    score = 100 - ABS(level - ownLevel) * 10;
    if (level <= BEGINNER_LEVEL && ownLevel <= BEGINNER_LEVEL) {
        return score;
    }
    if ((level - ownLevel < 0 ? -(level - ownLevel) : level - ownLevel) > MAX_LEVEL_DIFFERENCE) {
        score = 0;
    }
    return score;
}
