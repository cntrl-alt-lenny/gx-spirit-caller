typedef long long s64;

struct Path;
typedef struct Ov000V3 {
    int x;
    int y;
    int z;
} Vec3;

typedef struct {
    char _pad0[0x214];
    const struct Path *a214;
    int a218;
    int a21c;
    int a220;
    char _pad1[0x4c];
    struct {
        unsigned lo : 18;
        unsigned mode : 2;
        unsigned hi : 12;
    } f270;
} Ov011State;

extern Ov011State data_ov011_021d403c;
extern unsigned func_ov011_021cdb7c(void);
extern void func_ov000_021b37f8(Vec3 *out, const struct Path *path, int t);
extern int func_0208bf3c(int x);
extern void func_ov011_021d0fb0(int idx, int x, int y);
extern void func_ov011_021cc250(void);

void func_ov011_021cf0c8(void) {
    Ov011State *s = &data_ov011_021d403c;
    int sum, px, py;
    int x;

    if (func_ov011_021cdb7c() && s->f270.mode) {
        Vec3 t;
        sum = 0;
        func_ov000_021b37f8(&t, s->a214, s->a218);
        px = t.x;
        py = t.y;
        while (sum < 0x2000 && s->a218 < 0x1000) {
            s->a218 += 8;
            if (s->a218 > 0x1000) s->a218 = 0x1000;
            func_ov000_021b37f8(&t, s->a214, s->a218);
            int dy = py - t.y;
            int dx = px - t.x;
            sum += func_0208bf3c((int)(((s64)dx * dx + 0x800) >> 12) + (int)(((s64)dy * dy + 0x800) >> 12));
            px = t.x;
            py = t.y;
        }
        x = t.x;
        s->a21c = x;
        s->a220 = t.y;
        if (s->a218 >= 0x1000) s->f270.mode = 2;
    } else {
        x = s->a21c;
        py = s->a220;
    }
    func_ov011_021d0fb0(0, x, py);
    func_ov011_021cc250();
}
