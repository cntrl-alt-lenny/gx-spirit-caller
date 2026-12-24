/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "ov004_wifi_task.h"

extern const char *gOv004_WorldTypes[];     /* the number of SharedState.version as a text */
/* The names of the keys, */
extern char gOv004_KeyGameLevel[];
extern const char gOv004_KeyGameType[], gOv004_KeyWorldType[];
extern const char gOv004_KeyLimitOff[], gOv004_KeyAllWorld[];
/* and the parts of the filter: "game_type = '%d'" and what follows it. */
extern const char gOv004_FilterGameType[], gOv004_FilterWorldType[], gOv004_FilterMyWorld[];
extern const char gOv004_FilterAllWorld[], gOv004_FilterLimitOff[];
#define FIRST_DUEL_TYPE 1000

static inline int GetLevelKey(int isAnyLevel, int level) {
    isAnyLevel *= ANY_LEVEL;
    return isAnyLevel + level;
}

void Ov004_SearchForOpponent(WifiTask *task) {
    char filter[256];
    int isNew;
    ConnectScene *scene;

    isNew = TakeIsNew(task);
    if (isNew) {
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SEARCHING), DIALOG_CANCEL);
        Ov004_OpenPanel(PLAYER_SELF);
        func_020337d8(func_02032638(), 2, 30000);
        func_02033cec(&task->keys[KEY_DUEL_TYPE], gOv004_KeyGameType,
                      gOv004_Scene.settings[SEARCH_DUEL_TYPE] + FIRST_DUEL_TYPE);
        func_02033cec(&task->keys[KEY_WORLD], gOv004_KeyWorldType, gSharedState.version);
        func_02033cec(&task->keys[KEY_LEVEL], gOv004_KeyGameLevel,
                      GetLevelKey(gOv004_Scene.settings[SEARCH_LEVEL], data_0210586c->wifiLevel));
        func_02033cec(&task->keys[KEY_LIMIT_OFF], gOv004_KeyLimitOff,
                      gOv004_Scene.hasForbiddenCard);
        func_02033cec(&task->keys[KEY_ALL_WORLD], gOv004_KeyAllWorld,
                      gOv004_Scene.settings[SEARCH_WORLD]);
        func_02033d28(task->keys, SEARCH_KEYS);
        task->isMatching = 0;
    }
    if (task->isMatching == 0) {
        scene = &gOv004_Scene;
        OS_SPrintf(filter, gOv004_FilterGameType,
                   gOv004_Scene.settings[SEARCH_DUEL_TYPE] + FIRST_DUEL_TYPE);
        if (gOv004_Scene.settings[SEARCH_WORLD] == 0) {
            strcat(filter, gOv004_FilterWorldType);
            strcat(filter, gOv004_WorldTypes[gSharedState.version]);
        } else {
            strcat(filter, gOv004_FilterMyWorld);
            strcat(filter, gOv004_WorldTypes[gSharedState.version]);
            strcat(filter, gOv004_FilterAllWorld);
        }
        if (scene->settings[SEARCH_LIMIT] == 0) {
            strcat(filter, gOv004_FilterLimitOff);
        }
        task->isMatching = func_020336c8(func_02032638(), 2, filter);
    }
    Ov004_CheckMatching(task);
}
