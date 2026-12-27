#include "../game/scene2d.h"

/* Byte access keeps the original order of the loads from the saved caller. */
extern char data_02105824[];

int Scene_Pop(void) {
    int count = *(int *)(data_02105824 + 0x80);
    char *scene;

    if (count == 0) {
        return -1;
    }
    --count;
    scene = data_02105824 + count * sizeof(SavedScene);
    gSharedState.result = *(int *)(scene + 4);
    gSharedState.choice = *(int *)(scene + 8);
    gSharedState.unk044 = *(int *)(scene + 0xc);
    *(int *)(data_02105824 + 0x80) = count;
    return *(int *)scene;
}
