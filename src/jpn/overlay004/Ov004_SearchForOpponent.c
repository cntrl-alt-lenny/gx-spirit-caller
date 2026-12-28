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
        Wifi_SetSearchOption(Wifi_GetSession(), 2, 30000);
        Wifi_InitSearchKey(&task->keys[KEY_DUEL_TYPE], gOv004_KeyGameType,
                      gOv004_Scene.settings[SEARCH_DUEL_TYPE] + FIRST_DUEL_TYPE);
        Wifi_InitSearchKey(&task->keys[KEY_WORLD], gOv004_KeyWorldType, gSharedState.version);
        Wifi_InitSearchKey(&task->keys[KEY_LEVEL], gOv004_KeyGameLevel,
                      GetLevelKey(gOv004_Scene.settings[SEARCH_LEVEL], data_0210586c->wifiLevel));
        Wifi_InitSearchKey(&task->keys[KEY_LIMIT_OFF], gOv004_KeyLimitOff,
                      gOv004_Scene.hasForbiddenCard);
        Wifi_InitSearchKey(&task->keys[KEY_ALL_WORLD], gOv004_KeyAllWorld,
                      gOv004_Scene.settings[SEARCH_WORLD]);
        Wifi_RegisterSearchKeys(task->keys, SEARCH_KEYS);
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
        task->isMatching = Wifi_SearchForOpponent(Wifi_GetSession(), 2, filter);
    }
    Ov004_CheckMatching(task);
}
