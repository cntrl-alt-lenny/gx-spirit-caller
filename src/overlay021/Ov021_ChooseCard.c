#include "game/ov021_core.h"

/* Moves the cursor and turns the chosen card: with the keys, or with a touch, which moves the
 * cursor while it lasts and chooses when it ends. When the names are through, nothing works. */
int Ov021_ChooseCard(PairGame *game) {
    int x, y;
    int column, row;
    void *cursor;
    int flags;

    if (Script_GetSharedValue(SHARED_ROLL_FLAGS) & ROLL_NO_MORE_LINES) {
        ScriptObject_SetValue(Script_FindObject(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR),
            VALUE_ALPHA, 0);
        Ov021_DrawCardName(game);
        return 1;
    }
    if (game->delay > 0) {
        game->delay--;
        ScriptObject_SetValue(Script_FindObject(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR),
            VALUE_ALPHA, 0);
        Ov021_DrawCardName(game);
        return 1;
    }

    ScriptObject_SetValue(Script_FindObject(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR),
        VALUE_ALPHA, 31);
    int pressed = gKeys.pressed;
    int repeated = gKeys.repeated;
    int moved = 0;
    int chosen = 0;
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetPoint(&x, &y);
        /* A card takes 48 by 72 pixels, and the first one starts at 8, 24. */
        column = (x + 40) / 48 - 1;
        row = (y + 48) / 72 - 1;
        if (column >= 0 && column < COLUMNS && row >= 0 && row < ROWS) {
            game->column = column;
            game->row = row;
            moved = 1;
            if (Touch_IsReleased() != 0) {
                chosen = 1;
            }
        }
    } else if (pressed & KEY_A) {
        chosen = 1;
    } else if (repeated & (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN)) {
        if (repeated & KEY_LEFT) {
            if (--game->column < 0) {
                game->column = COLUMNS - 1;
            }
        } else if (repeated & KEY_RIGHT) {
            if (++game->column >= COLUMNS) {
                game->column = 0;
            }
        } else if (repeated & KEY_UP) {
            if (--game->row < 0) {
                game->row = ROWS - 1;
            }
        } else if (repeated & KEY_DOWN) {
            if (++game->row >= ROWS) {
                game->row = 0;
            }
        }
        moved = 1;
    }

    if (moved) {
        cursor = Script_FindObject(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR);
        flags = ScriptObject_GetValueThunk(cursor, VALUE_FLAGS) | OBJECT_MOVE;
        ScriptObject_SetValue(cursor, VALUE_X, TILE_X(game->column));
        ScriptObject_SetValue(cursor, VALUE_Y, TILE_Y(game->row));
        ScriptObject_SetValue(cursor, VALUE_FLAGS, flags);
    }
    if (chosen && game->faceUp[game->column + game->row * COLUMNS] == 0) {
        Ov021_TurnCard(game);
        ScriptObject_SetValue(Script_FindObject(game->script, OBJECT_3D, PAIR_OBJECT_CURSOR),
            VALUE_ALPHA, 0);
        game->stateDone = 1;
    }
    Ov021_DrawCardName(game);
    return 1;
}
