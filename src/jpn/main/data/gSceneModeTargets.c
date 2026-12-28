#include "../../game/story_tables.h"

/* Scene_RequestByMode reads -1 for no scene, a callback address or an index into gSceneTable. */
extern int Scene_ReturnOne(void);

volatile int gSceneModeTargets[58] = {
    (int)Scene_ReturnOne, 12, 24, -1, 14, -1, 15, -1, 16, -1,
    5, -1, 8, -1, 7, -1, 9, -1, 10, -1,
    11, -1, 2, -1, 18, -1, 19, -1, 20, -1,
    21, -1, 23, -1, 25, -1, 26, -1, 37, -1,
    33, -1, 28, -1, 29, -1, 31, -1, 32, -1,
    27, -1, 4, -1, 34, -1, 35, -1,
};
