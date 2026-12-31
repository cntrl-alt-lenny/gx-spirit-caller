#include "../game/ov011_core.h"

/* Starts an animation of the figures from its first frame. */
void Ov011_RestartPersonAnimation(int animation) {
    CellAnimation_SetFrame(gOv011_Map.personSprites[animation], 0);
}

/* The animation shows its last frame. */
int Ov011_IsPersonAnimationOver(int animation) {
    CellAnimation *sprite = gOv011_Map.personSprites[animation];

    return CellAnimation_GetFrame(sprite) == CellAnimation_GetFrameCount(sprite) - 1;
}
