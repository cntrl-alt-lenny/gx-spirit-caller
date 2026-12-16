typedef struct {
    int x, y, z;
} Vec;

extern Vec func_ov000_021b3ac0(void *path, int t);
extern int func_0208bf3c(int x);

static inline int square(int x) {
    return (int)(((long long)x * x + 0x800) >> 12);
}

static inline int distance(const Vec *a, const Vec *b) {
    int x = a->x - b->x;
    int y = a->y - b->y;
    int z = a->z - b->z;

    return func_0208bf3c(square(x) + square(y) + square(z));
}

int func_ov000_021b3ebc(void *path, short start, short end, short step) {
    int length = 0;
    Vec first, point, last;
    Vec prev;

    first = func_ov000_021b3ac0(path, 0);
    prev.x = first.x;
    prev.y = first.y;
    prev.z = 0;
    for (start += step; end > start; start += step) {
        Vec next;

        point = func_ov000_021b3ac0(path, start);
        next.x = point.x;
        next.y = point.y;
        next.z = point.z;
        length += distance(&prev, &next);
        prev.x = next.x;
        prev.y = next.y;
    }
    last = func_ov000_021b3ac0(path, end);
    return length + distance(&prev, &last);
}
