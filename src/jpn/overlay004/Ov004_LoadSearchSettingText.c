#include "../game/ov004_core.h"

/* One setting, or below 0 all with their titles. */
void Ov004_LoadSearchSettingText(int setting) {
    ConnectScene *scene;
    int i;
    int world;
    char *text;

    scene = &gOv004_Scene;
    if (setting < 0) {
        for (i = 0; i < SEARCH_SETTINGS + 1; i++) {
            text = GameText_Get(i + TEXT_SEARCH_SETTINGS);
            Ov004_LoadSearchText(i, text, 128);
        }
    }
    if (setting < 0 || setting == SEARCH_DUEL_TYPE) {
        text = GameText_Get(scene->settings[SEARCH_DUEL_TYPE] + TEXT_DUEL_TYPES);
        Ov004_LoadSearchText(SEARCH_SETTINGS + 1, text, 128);
    }
    if (setting < 0 || setting == SEARCH_WORLD) {
        if (scene->settings[SEARCH_WORLD] != 0) {
            world = TEXT_WHOLE_WORLD - TEXT_WORLDS;
        } else {
            world = gSharedState.version;
        }
        text = GameText_Get(world + TEXT_WORLDS);
        Ov004_LoadSearchText(SEARCH_SETTINGS + 2, text, 128);
    }
    if (setting < 0 || setting == SEARCH_LEVEL) {
        text = GameText_Get(scene->settings[SEARCH_LEVEL] + TEXT_LEVELS);
        Ov004_LoadSearchText(SEARCH_SETTINGS + 3, text, 128);
    }
    if (setting < 0 || setting == SEARCH_LIMIT) {
        text = GameText_Get(scene->settings[SEARCH_LIMIT] + TEXT_LIMITS);
        Ov004_LoadSearchText(SEARCH_SETTINGS + 4, text, 128);
    }
}
