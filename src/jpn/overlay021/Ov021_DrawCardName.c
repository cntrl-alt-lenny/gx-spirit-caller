#include "../game/ov021_core.h"

extern int func_0202b0ac(int card);     /* its name; nothing for card 0 */

/* The name of the card under the cursor, when it is face up. */
int Ov021_DrawCardName(PairGame *game) {
    char *tiles = G2_GetBG3CharPtr();
    int tile, card;
    char *name;

    MIi_CpuClearFast(0, tiles + 5 * TILE_SIZE, 0x800);
    tile = game->column + game->row * COLUMNS;
    if (game->faceUp[tile] != 0
        && (func_020221f8(SHARED_ROLL_FLAGS) & ROLL_NO_MORE_LINES) == 0) {
        card = game->cards[game->tiles[tile]];
    } else {
        card = 0;
    }
    name = (char *)func_0202b0ac(card);
    func_02001cec(&game->text, 32, 2);
    func_02001d48(data_02104e6c.language);
    func_02004f3c(&game->text, name, tiles + 5 * TILE_SIZE, 2, 3, 12);
    return 1;
}
