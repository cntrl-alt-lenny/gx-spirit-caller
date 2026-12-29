#include "../game/card_data.h"
#include "../game/ov021_core.h"

/* Card_GetName  its name; nothing for card 0 */

/* The name of the card under the cursor, when it is face up. */
int Ov021_DrawCardName(PairGame *game) {
    char *tiles = G2_GetBG3CharPtr();
    int tile, card;
    char *name;

    MIi_CpuClearFast(0, tiles + 5 * TILE_SIZE, 0x800);
    tile = game->column + game->row * COLUMNS;
    if (game->faceUp[tile] != 0
        && (Script_GetSharedValue(SHARED_ROLL_FLAGS) & ROLL_NO_MORE_LINES) == 0) {
        card = game->cards[game->tiles[tile]];
    } else {
        card = 0;
    }
    name = Card_GetName(card);
    Text_InitArea(&game->text, 32, 2);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_Draw(&game->text, name, tiles + 5 * TILE_SIZE, 2, 3, 12);
    return 1;
}
