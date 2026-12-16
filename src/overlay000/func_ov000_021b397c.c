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

extern void func_0208c428(v3i_t *a, v3i_t *b, v3i_t *result);
extern void func_0208c1a0(int *v, int *out);
extern void func_ov000_021b3c78(v3i_t *out, Curve *curve, int i);
extern v3i_t func_ov000_021b3d9c(Curve *curve, int i);

static inline void setTangent(Point *p, const v3i_t *v) {
    p->tangent.x = v->x;
    p->tangent.y = v->y;
    p->tangent.z = v->z;
}

void func_ov000_021b397c(Curve *curve) {
    int i;
    v3i_t next, prev;

    for (i = 1; i < curve->used - 1; i++) {
        func_0208c428(&curve->points[i + 1].position, &curve->points[i].position, &next);
        func_0208c428(&curve->points[i - 1].position, &curve->points[i].position, &prev);
        func_0208c1a0(&next.x, &next.x);
        func_0208c1a0(&prev.x, &prev.x);
        func_0208c428(&next, &prev, &curve->points[i].tangent);
        func_0208c1a0(&curve->points[i].tangent.x, &curve->points[i].tangent.x);
    }
    {
        v3i_t first;
        func_ov000_021b3c78(&first, curve, 0);
        setTangent(&curve->points[0], &first);
    }
    {
        v3i_t last;
        last = func_ov000_021b3d9c(curve, curve->used - 1);
        setTangent(&curve->points[curve->used - 1], &last);
    }
    curve->ready = 1;
}
