#include "../game/ov006_core.h"

/* The text about the pack: from its start, or from where the last page ended. */
int Ov006_DrawInfoPackText(PackInfo *info, int nextPage) {
    char *tiles = (char *)G2_GetBG3CharPtr() + INFO_TEXT_TILE * TILE_SIZE;
    char *string;
    int hasMore;

    MIi_CpuClearFast(0, tiles, INFO_TEXT_WIDTH * INFO_TEXT_HEIGHT * TILE_SIZE);
    if (info->pack == 0) {
        return 1;
    }
    Text_InitArea(&info->text, INFO_TEXT_WIDTH, INFO_TEXT_HEIGHT);
    Text_SetWidthModeForLanguage(gSave.language);
    if (!(nextPage && (string = info->moreText) && *string)) {
        string = PackText_GetText(info->pack);
    }
    Text_DrawWithOutline(&info->text, string, tiles, 6, 4, 12);
    info->moreText = info->text.rest;
    if (nextPage) {
        hasMore = 1;                /* after the last page comes the first one */
    } else {
        string = info->moreText;
        hasMore = 0;
        if (string && *string) {
            hasMore = 1;
        }
    }
    info->hasMoreText = hasMore;
    return 1;
}
