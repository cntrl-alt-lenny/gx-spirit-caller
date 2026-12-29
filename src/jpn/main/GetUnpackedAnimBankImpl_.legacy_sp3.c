#include "game/animation_bank.h"
#include "../game/cell_animation.h"
#include <nnsys/g2d_load.h>

#include "game/g2d_binary_file.h"

int GetUnpackedAnimBankImpl_(G2dBinaryFile *container, struct AnimationBank **out) {
    char *block = NNS_G2dFindBinaryBlock(container, 0x41424e4b);

    if (!block) {
        *out = 0;
        return 0;
    }
    NNS_G2dUnpackNAN(block + 8);
    *out = (struct AnimationBank *)(block + 8);
    return 1;
}
