typedef struct { int x, y, z; } v3i_t;

typedef struct {
    v3i_t position;
    v3i_t tangent;
    int duration;
} Point;

typedef struct {
    Point *points;
    int duration;
    int count;
} Path;

/* The wrapper is defined as void, but this caller uses the quotient from func_0208bed8 in r0. */
extern int func_0208bfa8(int a, int b);
extern void func_ov000_021b3838(v3i_t *out, v3i_t *p0, v3i_t *m0,
                                v3i_t *p1, v3i_t *m1, int t);

static inline int mul(int a, int b) {
    return (int)(((long long)a * b + 0x800) >> 12);
}

void func_ov000_021b3ac0(v3i_t *out, Path *path, int t) {
    int time = mul(t, path->duration);
    int elapsed = 0;
    int i = 0;
    v3i_t start, end;

    while (elapsed + path->points[i].duration < time && i < 100) {
        elapsed += path->points[i].duration;
        i++;
    }
    t = func_0208bfa8(time - elapsed, path->points[i].duration);
    start.x = mul(path->points[i].tangent.x, path->points[i].duration);
    start.y = mul(path->points[i].tangent.y, path->points[i].duration);
    start.z = mul(path->points[i].tangent.z, path->points[i].duration);
    end.x = mul(path->points[i + 1].tangent.x, path->points[i].duration);
    end.y = mul(path->points[i + 1].tangent.y, path->points[i].duration);
    end.z = mul(path->points[i + 1].tangent.z, path->points[i].duration);
    func_ov000_021b3838(out, &path->points[i].position, &start,
                             &path->points[i + 1].position, &end, t);
}
