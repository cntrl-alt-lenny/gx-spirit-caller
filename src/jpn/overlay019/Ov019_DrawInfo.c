#include "../game/ov019_core.h"

#define MOST_STARS 5
#define TEXT_AREA_WIDTH 144

typedef struct {
    char *texts[MOST_STARS + 1];
} Strengths;

/* Draws the name of the duelist, the name of their deck and its strength in stars. A long
 * name begins further to the left; a deck with a name that is too long shows text 0 instead. */
void Ov019_DrawInfo(DuelistInfo *info) {
    int duelist = info->duelist;
    int deck;
    int width, chapter;
    char *tiles;
    int x;
    char *text;

    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_NAME_TILE * TILE_SIZE,
        INFO_COLUMNS * 2 * TILE_SIZE);
    text = func_0202c06c(duelist + TEXT_DUELISTS);
    func_02001cec(&data_02102bb0, INFO_COLUMNS, 2);
    x = 0;
    width = func_02005488(text, 12);
    if (TEXT_AREA_WIDTH - width >= 20) {
        x += 20;
    } else {
        x += TEXT_AREA_WIDTH - 2 - width;
    }
    tiles = G2_GetBG1CharPtr();
    func_0200506c(&data_02102bb0, text, tiles + INFO_NAME_TILE * TILE_SIZE, x + 6, 1, 12);

    x = 0;
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_DECK_TILE * TILE_SIZE,
        INFO_COLUMNS * 2 * TILE_SIZE);
    duelist = func_020191dc(duelist);
    chapter = data_02104e6c.chapter;
    deck = func_020117b0(duelist, func_02018a88(chapter) - 1, chapter, data_02104e6c.part, 1);
    if (deck == 0) {
        text = func_0202c06c(0);
    } else {
        text = func_020119e0(deck);
    }
    func_02001cec(&data_02102bb0, INFO_COLUMNS, 2);
    width = func_02005488(text, 12);
    if (width > TEXT_AREA_WIDTH) {
        text = func_0202c06c(0);
        width = func_02005488(text, 12);
    }
    if (TEXT_AREA_WIDTH - width >= 20) {
        x += 20;
    } else {
        x += TEXT_AREA_WIDTH - 2 - width;
    }
    tiles = G2_GetBG1CharPtr();
    func_0200506c(&data_02102bb0, text, tiles + INFO_DECK_TILE * TILE_SIZE, x + 6, 1, 12);
    {
        Strengths strengths = *(Strengths *)gOv019_Strengths;
        int stars = func_02018ce8(func_02011a48(deck));

        if (stars > MOST_STARS) {
            stars = MOST_STARS;
        }
        /* The stars are Japanese letters. */
        func_02001d48(LANGUAGE_JAPANESE);
        MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_STARS_TILE * TILE_SIZE,
            INFO_STARS_COLUMNS * 3 * TILE_SIZE);
        text = strengths.texts[stars];
        func_02001cec(&data_02102bb0, INFO_STARS_COLUMNS, 3);
        width = func_02005488(text, 12);
        tiles = G2_GetBG1CharPtr();
        func_0200506c(&data_02102bb0, text, tiles + INFO_STARS_TILE * TILE_SIZE,
            (INFO_STARS_COLUMNS * 8 - width) / 2, 9, 12);
    }
    func_02001d48(data_02104e6c.language);
    info->duelistChanged = 0;
    info->portraitChanged = 1;
}
