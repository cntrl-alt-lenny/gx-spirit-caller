#include "../game/model_matrices.h"


#include <nitro/vec.h>

#include "../game/library_objects.h"

extern G3dGlobal gG3dGlobal;

void G3d_SetBasePosition(const Vec3 *src) {
    gG3dGlobal_BasePosition = *src;
    gG3dGlobal.flags &= ~0xa4u;
}
