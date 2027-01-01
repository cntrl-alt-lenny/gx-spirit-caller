#include "game/display_load.h"
#include "game/hw_registers.h"
#include <nitro/vec.h>

extern void VEC_CrossProduct(Vec3 *left, Vec3 *right, Vec3 *out);
extern int VEC_DotProduct(Vec3 *left, Vec3 *right);

void G3i_LookAt_(Vec3 *eye, Vec3 *up, Vec3 *target, int load, int *out) {
    Vec3 f, s, u;
    int tx, ty, tz;
    volatile int *port;

    f.x = eye->x - target->x;
    f.y = eye->y - target->y;
    f.z = eye->z - target->z;
    VEC_Normalize(&f, &f);
    VEC_CrossProduct(up, &f, &s);
    VEC_Normalize(&s, &s);
    VEC_CrossProduct(&f, &s, &u);
    if (load) {
        REG_MTX_MODE = 2;
        port = (volatile int *)&REG_MTX_LOAD_4X3;
        *port = s.x;
        *port = u.x;
        *port = f.x;
        *port = s.y;
        *port = u.y;
        *port = f.y;
        *port = s.z;
        *port = u.z;
        *port = f.z;
    }
    tx = -VEC_DotProduct(eye, &s);
    ty = -VEC_DotProduct(eye, &u);
    tz = -VEC_DotProduct(eye, &f);
    if (load) {
        *port = tx;
        *port = ty;
        *port = tz;
    }
    if (out) {
        out[0] = s.x;
        out[1] = u.x;
        out[2] = f.x;
        out[3] = s.y;
        out[4] = u.y;
        out[5] = f.y;
        out[6] = s.z;
        out[7] = u.z;
        out[8] = f.z;
        out[9] = tx;
        out[10] = ty;
        out[11] = tz;
    }
}
