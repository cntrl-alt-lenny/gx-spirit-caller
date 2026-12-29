#include "../game/ov006_core.h"

int Ov006_DrawInfoPackName(PackInfo *info) {
    char *tiles = G2_GetBG2CharPtr();
    char *name;
    int width;

    MIi_CpuClearFast(0, tiles + INFO_NAME_TILE * TILE_SIZE, MAP_COLUMNS * 3 * TILE_SIZE);
    Text_InitArea(&info->text, MAP_COLUMNS, 3);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetSpaceWidth(&info->text, 5);
    if (info->pack == 0) {
        name = GameText_Get(TEXT_ALL_CARDS);
    } else {
        name = PackText_GetName(info->pack);
    }
    width = Text_GetWidthWithSpaces(name, 12, 5);
    Text_DrawWithOutline(&info->text, name, tiles + INFO_NAME_TILE * TILE_SIZE, 128 - width / 2, 6, 12);
    Text_SetSpaceWidth(&info->text, -1);
    return 1;
}
