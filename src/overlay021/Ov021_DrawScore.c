#include "game/ov021_core.h"

#define TEXT_SCORE 0x30d            /* "SCORE" */

/* The number of pairs found, at the right of the top. */
int Ov021_DrawScore(PairGame *game) {
    char *tiles = G2_GetBG3CharPtr();
    int x;
    char *word;
    char string[0x20];

    MIi_CpuClearFast(0, tiles + 0x45 * TILE_SIZE, 0xc00);
    word = func_0202c0c0(TEXT_SCORE);
    sprintf(string, gOv021_ScoreFormat, word, game->score);
    x = 220 - func_020054a4(word, 12);
    if (x < 0) {
        x = 0;
    }
    func_02001d0c(&game->text, 32, 3);
    func_02001d68(data_02104f4c.language);
    func_02004f58(&game->text, string, tiles + 0x45 * TILE_SIZE, x, 6, 12);
    return 1;
}
