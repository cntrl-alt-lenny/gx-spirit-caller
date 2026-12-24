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
    text = GameText_Get(duelist + TEXT_DUELISTS);
    Text_InitArea(&gTextState, INFO_COLUMNS, 2);
    x = 0;
    width = Text_GetWidth(text, 12);
    if (TEXT_AREA_WIDTH - width >= 20) {
        x += 20;
    } else {
        x += TEXT_AREA_WIDTH - 2 - width;
    }
    tiles = G2_GetBG1CharPtr();
    Text_DrawWithOutline(&gTextState, text, tiles + INFO_NAME_TILE * TILE_SIZE, x + 6, 1, 12);

    x = 0;
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_DECK_TILE * TILE_SIZE,
        INFO_COLUMNS * 2 * TILE_SIZE);
    duelist = Duelist_GetPerson(duelist);
    chapter = gSave.chapter;
    deck = Deck_ChooseForPerson(duelist, Story_GetPhase(chapter) - 1, chapter, gSave.part, 1);
    if (deck == 0) {
        text = GameText_Get(0);
    } else {
        text = Deck_GetName(deck);
    }
    Text_InitArea(&gTextState, INFO_COLUMNS, 2);
    width = Text_GetWidth(text, 12);
    if (width > TEXT_AREA_WIDTH) {
        text = GameText_Get(0);
        width = Text_GetWidth(text, 12);
    }
    if (TEXT_AREA_WIDTH - width >= 20) {
        x += 20;
    } else {
        x += TEXT_AREA_WIDTH - 2 - width;
    }
    tiles = G2_GetBG1CharPtr();
    Text_DrawWithOutline(&gTextState, text, tiles + INFO_DECK_TILE * TILE_SIZE, x + 6, 1, 12);
    {
        Strengths strengths = *(Strengths *)gOv019_Strengths;
        int stars = Deck_LevelToStars(Deck_GetLevel(deck));

        if (stars > MOST_STARS) {
            stars = MOST_STARS;
        }
        /* The stars are Japanese letters. */
        Text_SetLanguage(LANGUAGE_JAPANESE);
        MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_STARS_TILE * TILE_SIZE,
            INFO_STARS_COLUMNS * 3 * TILE_SIZE);
        text = strengths.texts[stars];
        Text_InitArea(&gTextState, INFO_STARS_COLUMNS, 3);
        width = Text_GetWidth(text, 12);
        tiles = G2_GetBG1CharPtr();
        Text_DrawWithOutline(&gTextState, text, tiles + INFO_STARS_TILE * TILE_SIZE,
            (INFO_STARS_COLUMNS * 8 - width) / 2, 9, 12);
    }
    Text_SetLanguage(gSave.language);
    info->duelistChanged = 0;
    info->portraitChanged = 1;
}
