#include "../game/ov017_core.h"

/* Clears both parts of the window in both maps. */
void Ov017_HideEffectWindow(ChoiceList *unused0) {
    u16 *frameMap, *textMap;
    int i, j;

    frameMap = G2_GetBG2ScrPtr() + MAP_AT(0, 15);
    textMap = G2_GetBG1ScrPtr() + MAP_AT(0, 15);
    for (i = 0; i < 9; i++) {
        MIi_CpuClear16(0, &frameMap[i * MAP_COLUMNS], 12 * 2);
        MIi_CpuClear16(0, &textMap[i * MAP_COLUMNS], 12 * 2);
    }
    frameMap = G2_GetBG2ScrPtr() + MAP_SIZE / 2 + MAP_AT(12, 15);
    textMap = G2_GetBG1ScrPtr() + MAP_SIZE / 2 + MAP_AT(12, 15);
    for (j = 0; j < 9; j++) {
        MIi_CpuClear16(0, &frameMap[j * MAP_COLUMNS], 20 * 2);
        MIi_CpuClear16(0, &textMap[j * MAP_COLUMNS], 20 * 2);
    }
}
