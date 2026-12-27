#include <nitro/vec.h>

struct Vec {
    int x, y, z;
};
extern void VEC_CrossProduct(struct Vec *left, struct Vec *right, struct Vec *out);
extern int VEC_DotProduct(struct Vec *left, struct Vec *right);

void G3i_LookAt_(struct Vec *eye, struct Vec *up, struct Vec *target, int load, int *out) {
    struct Vec f, s, u;
    int tx, ty, tz;
    volatile int *port;

    f.x = eye->x - target->x;
    f.y = eye->y - target->y;
    f.z = eye->z - target->z;
    VEC_Normalize((int *)&f, (int *)&f);
    VEC_CrossProduct(up, &f, &s);
    VEC_Normalize((int *)&s, (int *)&s);
    VEC_CrossProduct(&f, &s, &u);
    if (load) {
        *(volatile int *)0x04000440 = 2;
        port = (volatile int *)0x0400045c;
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
