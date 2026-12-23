#include "../game/ov021_core.h"

/* An effect is 49 + the number of the archive of that name in sound_data.sdat. */
enum { SOUND_CARD_OPEN = 0x35, SOUND_SHINE2 = 0x4a };

/* What happens after a card was turned, by the frame. After the first card the player chooses
 * again; two different cards are turned back; after five pairs there is a new round. */
int Ov021_CompareCards(PairGame *game) {
    void *object;
    int i;
    int flags;

    if (game->timer == 15) {
        func_020371b8(SOUND_CARD_OPEN, -1, 0, 1);
    } else if (game->timer == 30) {
        int tile = game->column + game->row * COLUMNS;

        game->faceUp[tile] = 1;
        game->chosen[game->chosenCount] = tile;
        game->chosenCount++;
        if (game->chosenCount < 2) {
            func_0202165c((void *)func_0202160c(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR),
                VALUE_ALPHA, 31);
            game->stateDone = 1;
        } else {
            game->isPair = game->tiles[game->chosen[0]] == game->tiles[game->chosen[1]];
        }
    } else if (game->timer == 45 && game->isPair != 0) {
        for (i = 0; i < 2; i++) {
            object = (void *)func_0202160c(game->script, OBJECT_3D, i + PAIR_OBJECT_MARK);
            func_0202165c(object, VALUE_X, TILE_X(game->chosen[i] % COLUMNS));
            func_0202165c(object, VALUE_Y, TILE_Y(game->chosen[i] / COLUMNS));
            func_0202165c(object, VALUE_Z, 2);
            func_0202165c(object, VALUE_FLAGS, OBJECT_ON);
        }
        game->score++;
        game->pairsFound++;
        func_020371b8(SOUND_SHINE2, -1, 0, 1);
        Ov021_DrawScore(game);
    } else if (game->timer == 60 && game->isPair == 0) {
        for (i = 0; i < 2; i++) {
            object = (void *)func_0202160c(game->script, OBJECT_3D,
                game->chosen[i] + PAIR_OBJECT_TILE);
            func_0202165c(object, VALUE_FLAGS,
                (func_02021668(object, VALUE_FLAGS) & ~OBJECT_FACE_UP) | OBJECT_TURN);
        }
    } else if (game->timer == 90) {
        if (game->pairsFound >= PAIRS) {
            for (i = 0; i < TILES; i++) {
                object = (void *)func_0202160c(game->script, OBJECT_3D, i + PAIR_OBJECT_TILE);
                flags = func_02021668(object, VALUE_FLAGS) | OBJECT_LEAVE;
                func_0202165c(object, VALUE_FLAGS, flags);
            }
        } else {
            if (game->tiles[game->chosen[0]] != game->tiles[game->chosen[1]]) {
                game->faceUp[game->chosen[0]] = 0;
                game->faceUp[game->chosen[1]] = 0;
            }
            func_0202165c((void *)func_0202160c(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR),
                VALUE_ALPHA, 31);
            game->chosenCount = 0;
            game->stateDone = 1;
        }
    } else if (game->timer == 165) {
        Ov021_DealCards(game);
        game->stateDone = 1;
    }
    Ov021_DrawCardName(game);
    return 1;
}
