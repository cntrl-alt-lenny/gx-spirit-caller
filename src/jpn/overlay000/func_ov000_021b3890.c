#include <nitro/vec.h>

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

extern void func_ov000_021b3b8c(v3i_t *out, Curve *curve, int i);
extern v3i_t func_ov000_021b3cb0(Curve *curve, int i);

static inline void setTangent(Point *p, const v3i_t *v) {
    p->tangent.x = v->x;
    p->tangent.y = v->y;
    p->tangent.z = v->z;
}

void func_ov000_021b3890(Curve *curve) {
    int i;
    v3i_t next, prev;

    for (i = 1; i < curve->used - 1; i++) {
        VEC_Subtract(&curve->points[i + 1].position, &curve->points[i].position, &next);
        VEC_Subtract(&curve->points[i - 1].position, &curve->points[i].position, &prev);
        VEC_Normalize(&next.x, &next.x);
        VEC_Normalize(&prev.x, &prev.x);
        VEC_Subtract(&next, &prev, &curve->points[i].tangent);
        VEC_Normalize(&curve->points[i].tangent.x, &curve->points[i].tangent.x);
    }
    {
        v3i_t first;
        func_ov000_021b3b8c(&first, curve, 0);
        setTangent(&curve->points[0], &first);
    }
    {
        v3i_t last;
        last = func_ov000_021b3cb0(curve, curve->used - 1);
        setTangent(&curve->points[curve->used - 1], &last);
    }
    curve->ready = 1;
}
