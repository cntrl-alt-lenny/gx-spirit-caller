#include "../game/model_matrices.h"
#include "../game/model_globals.h"
#include <nitro/vec.h>

#include "../game/library_objects.h"

void G3d_SetBaseScale(const Vec3 *src) {
    gG3dGlobal_BaseScale = *src;
    gG3dGlobal.flags &= ~0xa4u;
}
