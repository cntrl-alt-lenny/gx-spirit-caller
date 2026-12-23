typedef long long s64;
extern unsigned int func_ov011_021d1210(int i);
extern unsigned int func_ov011_021d11f0(int i);
extern unsigned int func_ov011_021d0ffc(int arg0);
extern void func_ov011_021d1080(int id, int *outX, int *outY);
extern int func_0208bf3c(int x);
struct State { char pad[0x268]; unsigned low:5; unsigned area:4; unsigned high:23; };
extern struct State data_ov011_021d403c;
typedef struct { unsigned short x, y; } Pair;
typedef struct { unsigned char count; char pad[9]; Pair points[16]; unsigned char keys[40]; } Row;
extern Row data_ov011_021d334a[];
typedef struct { int x, y; } Point;
static inline int length(int dx, int dy) {
    return func_0208bf3c((int)(((s64)dx * dx + 0x800) >> 12) + (int)(((s64)dy * dy + 0x800) >> 12));
}
int func_ov011_021d0cac(Point pos, int *out) {
    struct State *state = &data_ov011_021d403c;
    int i, best, distance;
    int px, py;
    Row *base;
    distance = 0x7fffffff;
    best = 0;
    for (i = 1; i < 10; i++) {
        if (!func_ov011_021d1210(i)) continue;
        if (!func_ov011_021d11f0(i)) continue;
        if (func_ov011_021d0ffc(i) != 0 && func_ov011_021d0ffc(i) != 2) continue;
        {
            int dx, dy, d;
            func_ov011_021d1080(i, &px, &py);
            dx = pos.x - px;
            dy = pos.y - py;
            d = length(dx, dy);
            if (distance > d) { distance = d; best = i; }
        }
    }
    base = &data_ov011_021d334a[state->area - 1];
    for (i = 0; i < base->count; i++) {
        int dx, dy, d;
        dx = (base->points[i].x << 12) - pos.x;
        dy = (base->points[i].y << 12) - pos.y;
        d = length(dx, dy);
        if (distance > d) { distance = d; best = i + 0x11; }
    }
    *out = best;
    return distance == 0x7fffffff ? 0 : distance;
}
