#include "../game/ov021_core.h"

/* Turns the card under the cursor face up. */
int Ov021_TurnCard(PairGame *game) {
    int index = game->row;
    int column = game->column;
    void *object;
    int flags;

    /* PAIR_OBJECT_TILE + row * COLUMNS */
    index = (index + 1) * COLUMNS;
    object = (void *)func_0202160c(game->script, OBJECT_3D, index + column);
    flags = func_02021668(object, VALUE_FLAGS) | (OBJECT_FACE_UP | OBJECT_TURN);
    func_0202165c(object, VALUE_FLAGS, flags);
    return 1;
}
