typedef long long s64;
typedef struct {
    int x, y, z;
} Vec3;

struct M44 { int m[16]; };
struct Mtx { int m[16]; };

extern struct M44 data_ov000_021b63bc;
extern void MTX_Concat44(struct M44 *a, struct M44 *b, struct M44 *out);
extern void MTX_TransApply44(struct Mtx *src, struct Mtx *dst, int x, int y, int z);

void func_ov000_021b3838(Vec3 *out, const Vec3 *a, const Vec3 *b, const Vec3 *c, const Vec3 *d, int t) {
    union {
        struct M44 matrix;
        struct Mtx transform;
        struct { Vec3 point; int w; } rows[4];
    } m;
    int t2, t3;

    m.matrix.m[0] = a->x;
    m.matrix.m[1] = a->y;
    m.matrix.m[2] = a->z;
    m.matrix.m[3] = 0;
    m.matrix.m[4] = c->x;
    m.matrix.m[5] = c->y;
    m.matrix.m[6] = c->z;
    m.matrix.m[7] = 0;
    m.matrix.m[8] = b->x;
    m.matrix.m[9] = b->y;
    m.matrix.m[10] = b->z;
    m.matrix.m[11] = 0;
    m.matrix.m[12] = d->x;
    m.matrix.m[13] = d->y;
    m.matrix.m[14] = d->z;
    m.matrix.m[15] = 0;
    MTX_Concat44(&data_ov000_021b63bc, &m.matrix, &m.matrix);
    t2 = (int)(((s64)t * t + 0x800) >> 12);
    t3 = (int)(((s64)t2 * t + 0x800) >> 12);
    MTX_TransApply44(&m.transform, &m.transform, t3, t2, t);
    *out = m.rows[3].point;
}
