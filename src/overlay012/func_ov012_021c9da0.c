struct Ov000V3 { int x, y, z; };
extern char data_ov012_021cc6a0[];
struct Path;
extern void func_ov000_021b37f8(struct Ov000V3 *out, const struct Path *path, int t);
extern void func_ov000_021aaa20(struct Ov000V3 a, struct Ov000V3 b);

static inline struct Ov000V3 pathPoint(const struct Path *path, int t) {
    struct Ov000V3 point;
    func_ov000_021b37f8(&point, path, t);
    return point;
}

int func_ov012_021c9da0(unsigned short *p) {
    struct Ov000V3 position;
    position = pathPoint(*(const struct Path **)(data_ov012_021cc6a0 + 0x524), 0x1000 - *p);
    struct Ov000V3 origin = {0, 0, 0};
    func_ov000_021aaa20(origin, position);
    --*p;
    return 1;
}
