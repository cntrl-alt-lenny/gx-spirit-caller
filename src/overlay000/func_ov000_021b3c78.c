#include <nitro/vec.h>

typedef long long s64;
typedef struct { int x, y, z; } v3i_t;

typedef struct {
    v3i_t position;
    v3i_t tangent;
    int duration;
} PathPoint;

typedef struct {
    PathPoint *points;
} Path;

/* The legacy wrapper is typed void, but this caller uses its result in r0. */
extern int func_0208bfa8(int, int);

void func_ov000_021b3c78(v3i_t *out, Path *path, int i) {
    v3i_t v;

    VEC_Subtract(&path->points[i + 1].position, &path->points[i].position, &v);
    v.x = func_0208bfa8(3 * v.x, path->points[i].duration);
    v.y = func_0208bfa8(3 * v.y, path->points[i].duration);
    v.z = func_0208bfa8(3 * v.z, path->points[i].duration);
    VEC_Subtract(&v, &path->points[i + 1].tangent, &v);
    v.x = (int)(((s64)v.x * 0x800 + 0x800) >> 12);
    v.y = (int)(((s64)v.y * 0x800 + 0x800) >> 12);
    v.z = (int)(((s64)v.z * 0x800 + 0x800) >> 12);
    *out = v;
}
