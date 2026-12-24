#include "../game/ov021_core.h"

extern u32 data_020c7210[];             /* the script of the pair game */

/* Deals a round: picks five cards, shuffles them, and lays them out face down. */
int Ov021_DealCards(PairGame *game) {
    int i;
    void *object;
    char *path;

    if (game->script == 0) {
        game->script = Script_Open(data_020c7210);
        Script_Start(game->script);
    }
    for (i = 0; i < TILES; i++) {
        game->faceUp[i] = 0;
    }
    game->chosenCount = 0;
    game->pairsFound = 0;
    Ov021_PickCards(game);
    Ov021_ShuffleCards(game);

    object = (void *)Script_FindObject(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR);
    ScriptObject_SetValue(object, VALUE_X, TILE_X(game->column));
    ScriptObject_SetValue(object, VALUE_Y, TILE_Y(game->row));
    ScriptObject_SetValue(object, VALUE_Z, 2);
    ScriptObject_SetValue(object, VALUE_FLAGS, OBJECT_ON | OBJECT_MOVE);
    ScriptObject_SetValue((void *)Script_FindObject(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR),
        VALUE_ALPHA, 0);
    for (i = 0; i < TILES; i++) {
        object = (void *)Script_FindObject(game->script, OBJECT_3D, i + PAIR_OBJECT_TILE);
        ScriptObject_SetValue(object, VALUE_PICTURE, game->tiles[i]);
        ScriptObject_SetValue(object, VALUE_X, TILE_X(i % COLUMNS));
        ScriptObject_SetValue(object, VALUE_Y, TILE_Y(i / COLUMNS));
        ScriptObject_SetValue(object, VALUE_Z, 0);
        ScriptObject_SetValue(object, VALUE_DELAY, i * 3);
        ScriptObject_SetValue(object, VALUE_FLAGS, OBJECT_ON | OBJECT_APPEAR | OBJECT_MOVE);
        ScriptObject_SetValue((void *)Script_FindObject(game->script, OBJECT_3D, i + PAIR_OBJECT_TILE),
            VALUE_ALPHA, 31);
    }
    for (i = 0; i < 1 + PAIRS; i++) {
        object = (void *)Script_FindObject(game->script, OBJECT_3D, i + PAIR_OBJECT_PICTURE);
        ScriptObject_SetValue(object, VALUE_PICTURE, i);
        ScriptObject_SetValue(object, VALUE_FLAGS, OBJECT_ON | OBJECT_LOAD);
        ScriptObject_SetValue((void *)Script_FindObject(game->script, OBJECT_3D, i + PAIR_OBJECT_PICTURE),
            VALUE_ALPHA, 0);
    }
    for (i = 0, path = game->paths[0]; i < 1 + PAIRS; i++, path += 0x20) {
        Script_SetPath(i, (int)path);
        path[0] = 0;
        sprintf(path, gOv021_CardPathFormat, i == 0 ? 0 : game->cards[i - 1]);
    }
    game->delay = 60;
    Ov021_ShowPairGame(game, 1);
    Ov021_InitPairGameLayer(game);
    return 1;
}
