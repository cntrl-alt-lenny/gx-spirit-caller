typedef struct { int x, y, z; } v3i_t;

typedef struct {
    v3i_t position;
    v3i_t tangent;
    int duration;
} Point;

typedef struct {
    Point *points;
    int unk4;
    int count;
} Path;

extern void func_0208c428(v3i_t *a, v3i_t *b, v3i_t *result);
extern int func_0208c2e0(int *v);
/* The division wrapper passes the integer result of func_0208bed8 back in r0. */
extern int func_0208bfa8(int a, int b);

static inline int mul(int a, int b) {
    return (int)(((long long)a * b + 0x800) >> 12);
}

void func_ov000_021b4328(Path *path) {
    int i;

    for (i = 1; i < path->count - 1; i++) {
        v3i_t prev, next;
        int a, b, scale;

        func_0208c428(&path->points[i].position, &path->points[i - 1].position, &prev);
        a = func_0208bfa8(func_0208c2e0(&prev.x), path->points[i - 1].duration);
        func_0208c428(&path->points[i + 1].position, &path->points[i].position, &next);
        b = func_0208bfa8(func_0208c2e0(&next.x), path->points[i].duration);
        scale = func_0208bfa8(mul(mul(a, b), 0x4000), mul(a + b, a + b));
        path->points[i].tangent.x = mul(path->points[i].tangent.x, scale);
        path->points[i].tangent.y = mul(path->points[i].tangent.y, scale);
        path->points[i].tangent.z = mul(path->points[i].tangent.z, scale);
    }
}
