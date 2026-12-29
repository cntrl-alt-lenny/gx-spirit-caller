#include "../game/model_globals.h"
#include "../game/model_matrices.h"

#include <nitro/vec.h>

#include "../game/library_objects.h"

void G3d_SetBasePosition(const Vec3 *src) {
    gG3dGlobal_BasePosition = *src;
    gG3dGlobal.flags &= ~0xa4u;
}
