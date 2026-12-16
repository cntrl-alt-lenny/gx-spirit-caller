typedef struct { int x, y; } vec_t;
typedef struct { short x, y; } point_t;

extern void func_ov011_021d2290(point_t *out, vec_t in);

int func_ov000_021b4db4(void *context, const point_t *point, vec_t in) {
    union {
        point_t point;
        unsigned short coords[2];
    } converted, tmp;
    point_t pos;

    func_ov011_021d2290(&tmp.point, in);
    converted.coords[0] = tmp.coords[0];
    converted.coords[1] = tmp.coords[1];
    pos = converted.point;
    return point->x == pos.x && point->y == pos.y;
}
