typedef struct Ov000V3 {
    int x, y, z;
} Vec;

struct Path;
extern void func_ov000_021b39d4(Vec *out, const struct Path *path, int t);
extern int FX_Sqrt(int x);

static inline int square(int x) {
    return (int)(((long long)x * x + 0x800) >> 12);
}

static inline int distance(const Vec *a, const Vec *b) {
    int x = a->x - b->x;
    int y = a->y - b->y;
    int z = a->z - b->z;

    return FX_Sqrt(square(x) + square(y) + square(z));
}

int func_ov000_021b3dd0(const struct Path *path, short start, short end, short step) {
    int length = 0;
    Vec first, point, last;
    Vec prev;

    func_ov000_021b39d4(&first, path, 0);
    prev.x = first.x;
    prev.y = first.y;
    prev.z = 0;
    for (start += step; end > start; start += step) {
        Vec next;

        func_ov000_021b39d4(&point, path, start);
        next.x = point.x;
        next.y = point.y;
        next.z = point.z;
        length += distance(&prev, &next);
        prev.x = next.x;
        prev.y = next.y;
    }
    func_ov000_021b39d4(&last, path, end);
    return length + distance(&prev, &last);
}
