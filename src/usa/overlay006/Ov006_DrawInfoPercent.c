#include "../game/ov006_tables.h"

int Ov006_DrawInfoPercent(PackInfo *info) {
    char text[64];
    char *tiles = G2_GetBG3CharPtr();

    MIi_CpuClearFast(0, tiles + INFO_PERCENT_TILE * TILE_SIZE, MAP_COLUMNS * 2 * TILE_SIZE);
    Text_InitArea(&info->text, MAP_COLUMNS, 2);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetSpaceWidth(&info->text, 5);
    if (info->isAllCards) {
        int percent;
        int perMille;

        perMille = info->perMille;
        percent = perMille / 10;

        if (percent >= 50) {
            OS_SPrintf(text, GameText_Get(TEXT_CARDS_COLLECTED), info->owned, percent % 1000,
                perMille % 10);
            if (info->perMille / 10 >= 100) {
                strcat(text, gSave.language == LANGUAGE_JAPANESE ? gOv006_StarText
                    : gOv006_ExclamationText);
            }
        } else {
            OS_SPrintf(text, GameText_Get(TEXT_CARDS), info->owned);
        }
    } else {
        OS_SPrintf(text, GameText_Get(TEXT_COLLECTED), info->perMille / 10 % 1000);
        if (info->perMille / 10 >= 100) {
            strcat(text, gSave.language == LANGUAGE_JAPANESE ? gOv006_StarText
                : gOv006_ExclamationText);
        }
    }
    Text_DrawWithOutline(&info->text, text, tiles + INFO_PERCENT_TILE * TILE_SIZE,
        248 - Text_GetWidthWithSpaces(text, 12, 5), 3, 12);
    Text_SetSpaceWidth(&info->text, -1);
    return 1;
}
