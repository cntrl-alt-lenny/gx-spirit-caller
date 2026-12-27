#include "../game/scene2d.h"

/* Keep the stack base as an address for the original register order. */
extern char data_02105824[];
extern int Scene_GetMode(void);

void Scene_Push(void) {
    u32 base = (u32)data_02105824;
    u32 count = *(u32 *)(base + 0x80);
    SavedScene *scene;

    *(u32 *)(base + 0x80) = count + 1;
    scene = (SavedScene *)(count * sizeof(SavedScene) + base);
    *(int *)(count * sizeof(SavedScene) + base) = Scene_GetMode();
    scene->result = gSharedState.result;
    scene->choice = gSharedState.choice;
    scene->unk0c = gSharedState.unk044;
}
