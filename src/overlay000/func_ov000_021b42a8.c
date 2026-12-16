typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    Vec position;
    Vec tangent;
    int duration;
} Point;

typedef struct {
    Point *points;
    int time;
    int count;
} Path;

void func_ov000_021b42a8(Path *path, const Vec *position, int duration) {
    Vec *dest;

    if (path->count == 0) {
        path->time = 0;
    } else {
        path->points[path->count - 1].duration = duration;
        path->time += path->points[path->count - 1].duration;
    }
    dest = &path->points[path->count++].position;
    dest->x = position->x;
    dest->y = position->y;
    dest->z = position->z;
}
