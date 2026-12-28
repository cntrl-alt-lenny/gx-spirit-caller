struct Vec {
    int x, y, z;
};

typedef struct {
    int w[12];
} blob48_02023214_t;

typedef struct {
    char pad[0x68];
    struct Vec eye, target, up, offset;
    char pad98[0x36];
    unsigned short active : 1;
    unsigned short rest : 15;
} Camera;

typedef struct {
    blob48_02023214_t a, b;
    struct Vec eye, target, up;
    char pad84[0x1c];
    float f;
} State;

struct Object3dView;
extern struct Object3dView *Object3d_GetView(int index);
extern void G3i_LookAt_(struct Vec *eye, struct Vec *up, struct Vec *target, int load, int *out);
extern void Matrix_TransposeBasis(int *in, int *out);
extern int Script_SetBillboardMatrix(const blob48_02023214_t *src);
extern void G3i_PerspectiveW_(int, int, int aspect, int nearz, int farz, int scale, int load,
        int *out);
extern blob48_02023214_t gScriptCameraMatrix;

int Script_ApplyCamera(Camera *p) {
    blob48_02023214_t m, t;
    struct Vec eye, target;
    State *s;

    if (!p->active) {
        return 1;
    }
    p->eye.x <<= 4;
    p->eye.y <<= 4;
    p->eye.z <<= 4;
    p->target.x <<= 4;
    p->target.y <<= 4;
    p->target.z <<= 4;
    p->offset.x <<= 4;
    p->offset.y <<= 4;
    p->offset.z <<= 4;
    eye.x = p->eye.x + p->offset.x;
    eye.y = p->eye.y + p->offset.y;
    eye.z = p->eye.z + p->offset.z;
    target.x = p->target.x + p->offset.x;
    target.y = p->target.y + p->offset.y;
    target.z = p->target.z + p->offset.z;
    G3i_LookAt_(&eye, &p->up, &target, 1, m.w);
    s = (State *)Object3d_GetView(0); /* the members of the view that this file writes */
    s->a = m;
    s->b = m;
    s->eye = eye;
    s->target = target;
    s->up = p->up;
    s->f = 30.0f;
    Object3d_GetView(1);
    t = m;
    t.w[9] = 0;
    t.w[10] = 0;
    t.w[11] = 0;
    Matrix_TransposeBasis(t.w, t.w);
    Script_SetBillboardMatrix(&t);
    gScriptCameraMatrix = t;
    *(volatile int *)0x04000440 = 0;
    *(volatile int *)0x04000454 = 0;
    G3i_PerspectiveW_(0x800, 0xddb, 0x1555, 0x100, 0x800000, 0x1000, 1, 0);
    *(volatile int *)0x04000440 = 3;
    *(volatile int *)0x04000454 = 0;
    p->eye.x >>= 4;
    p->eye.y >>= 4;
    p->eye.z >>= 4;
    p->target.x >>= 4;
    p->target.y >>= 4;
    p->target.z >>= 4;
    p->offset.x >>= 4;
    p->offset.y >>= 4;
    p->offset.z >>= 4;
    return 1;
}
