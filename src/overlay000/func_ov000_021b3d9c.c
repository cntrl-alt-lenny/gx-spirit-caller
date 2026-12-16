typedef struct { int x, y, z; } v3i_t;
typedef struct {
    v3i_t position, tangent;
    int duration;
} Point;

typedef struct { Point *points; } Curve;

/* The existing void stub leaves the quotient in r0, consumed here. */
extern int func_0208bfa8(int, int);
extern void func_0208c428(v3i_t *a, v3i_t *b, v3i_t *result);

v3i_t func_ov000_021b3d9c(Curve *curve, int i) {
    v3i_t v;

    func_0208c428(&curve->points[i].position, &curve->points[i - 1].position, &v);
    v.x = func_0208bfa8(v.x * 3, curve->points[i - 1].duration);
    v.y = func_0208bfa8(v.y * 3, curve->points[i - 1].duration);
    v.z = func_0208bfa8(v.z * 3, curve->points[i - 1].duration);
    func_0208c428(&v, &curve->points[i - 1].tangent, &v);
    v.x = ((long long)v.x * 0x800 + 0x800) >> 12;
    v.y = ((long long)v.y * 0x800 + 0x800) >> 12;
    v.z = ((long long)v.z * 0x800 + 0x800) >> 12;
    return v;
}
