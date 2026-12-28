#include "../game/ov003_core.h"

/* A duelist is drawn from three animations of one set, the player from the parts of the closet. */
void Ov003_AddFigure(Janken *janken, int side) {
    u32 looks;
    int index = SIDE_INDEX(side);

    if (gSharedState_DuelistIds[index] == 0) {
        if (side != SIDE_PLAYER) {
            looks = gSharedState.opponentLooks;
        } else {
            looks = gSave.looks;
        }
        Ov003_AddFigurePart(janken, side, PART_HAIR, 0, 0, 0, 3);
        Ov003_AddFigurePart(janken, side, PART_HAIR, 0, 1, 4, 3);
        Ov003_AddFigurePart(janken, side, PART_FACE, 0, 0, 1, 3);
        Ov003_AddFigurePart(janken, side, PART_CLOTHES, 0, 0, 3, 3);
        /* These clothes leave no room for a duel disk. */
        if (((looks & LOOKS_CLOTHES) >> LOOKS_CLOTHES_SHIFT) != 6 &&
            ((looks & LOOKS_CLOTHES) >> LOOKS_CLOTHES_SHIFT) != 11) {
            Ov003_AddFigurePart(janken, side, PART_DISK, 0, 0, 2, 3);
        }
        if ((looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) {
            Ov003_AddFigurePart(janken, side, PART_SPIRIT, 0, 0, 5, 3);
        }
    } else {
        Ov003_AddFigurePart(janken, side, 0, 0, 0, 3, 3);
        Ov003_AddFigurePart(janken, side, 0, 1, 0, 2, 3);
        Ov003_AddFigurePart(janken, side, 0, 2, 0, 2, 3);
        if (Ov003_HasSpirit(janken, gSharedState_DuelistIds[index])) {
            Ov003_AddFigurePart(janken, side, PART_SPIRIT, 0, 0, 5, 3);
        }
    }
}
