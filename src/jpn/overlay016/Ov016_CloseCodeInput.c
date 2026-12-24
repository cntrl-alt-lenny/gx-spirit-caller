#include "../game/ov016_core.h"

/* Frees the sprites of the upper screen. */
int Ov016_CloseCodeInput(CodeInput *input) {
    if (input->files[0] != 0) {
        SpriteSet_Free(input->animationBank, input->sprites, input->files);
        input->files[1] = 0;
        input->files[0] = 0;
    }
    return 1;
}
