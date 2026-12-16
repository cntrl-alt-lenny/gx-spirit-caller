typedef struct { int x, y, z; } v3i_t;
typedef struct {
    v3i_t position, tangent;
    int duration;
} Point;

typedef struct {
    Point *points;
    int unk04, used, capacity;
    unsigned ready : 1;
} Curve;

/* As in 021b3d9c, the void stub leaves the quotient in r0. */
extern int func_0208bfa8(int, int);
extern void func_0208c45c(v3i_t *a, v3i_t *b, v3i_t *result);
extern void func_ov000_021b3c78(v3i_t *out, Curve *curve, int i);
extern v3i_t func_ov000_021b3d9c(Curve *curve, int i);

static inline void setTangent(Point *p, const v3i_t *v) {
    p->tangent.x = v->x;
    p->tangent.y = v->y;
    p->tangent.z = v->z;
}

void func_ov000_021b4014(Curve *curve) {
    v3i_t sum, prev, a, b, start, incoming, outgoing, end;
    int i;

    func_ov000_021b3c78(&start, curve, 0);
    prev = start;
    for (i = 1; i < curve->used - 1; i++) {
        int left, right;
        incoming = func_ov000_021b3d9c(curve, i);
        a.x = incoming.x;
        a.y = incoming.y;
        a.z = incoming.z;
        func_ov000_021b3c78(&outgoing, curve, i);
        b.x = outgoing.x;
        b.y = outgoing.y;
        b.z = outgoing.z;
        a.x = ((long long)a.x * curve->points[i].duration + 0x800) >> 12;
        a.y = ((long long)a.y * curve->points[i].duration + 0x800) >> 12;
        a.z = ((long long)a.z * curve->points[i].duration + 0x800) >> 12;
        b.x = ((long long)b.x * curve->points[i - 1].duration + 0x800) >> 12;
        b.y = ((long long)b.y * curve->points[i - 1].duration + 0x800) >> 12;
        b.z = ((long long)b.z * curve->points[i - 1].duration + 0x800) >> 12;
        func_0208c45c(&a, &b, &sum);
        left = curve->points[i - 1].duration;
        right = curve->points[i].duration;
        sum.x = func_0208bfa8(sum.x, left + right);
        sum.y = func_0208bfa8(sum.y, left + right);
        sum.z = func_0208bfa8(sum.z, left + right);
        setTangent(&curve->points[i - 1], &prev);
        prev.x = sum.x;
        prev.y = sum.y;
        prev.z = sum.z;
    }
    end = func_ov000_021b3d9c(curve, curve->used - 1);
    setTangent(&curve->points[curve->used - 1], &end);
    setTangent(&curve->points[curve->used - 2], &prev);
}
