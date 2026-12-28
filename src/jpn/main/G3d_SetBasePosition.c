#include "../game/model_matrices.h"

/* G3d_SetBasePosition: clone of G3d_SetBaseScale against gG3dGlobal_BasePosition. */

#include <nitro/vec.h>

typedef struct {
    char         _pad[0xfc];
    unsigned int f_fc;
} state_020822c8_t;

extern state_020822c8_t  gG3dGlobal;

void G3d_SetBasePosition(const Vec3 *src) {
    gG3dGlobal_BasePosition = *src;
    gG3dGlobal.f_fc &= ~0xa4u;
}
