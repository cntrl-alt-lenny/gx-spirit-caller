struct Bytes { signed char v[5][5][5]; };
extern const struct Bytes data_ov011_021d314c;
struct Pair { short x,y; };
extern const struct Pair data_ov011_021d31ca[][6];
extern char data_ov011_021d3f20[];
struct Selection { unsigned int low:5; unsigned int col:4; unsigned int row:4; unsigned int rest:19; };
static inline int getRow(void) {
    return ((struct Selection *)(data_ov011_021d3f20 + 0x2a4))->row;
}
struct State { char pad[0x214]; void *handle; int f218; char pad2[0x10]; int f22c; char pad3[0x40]; unsigned int flags; };
extern struct State data_ov011_021d3f5c;
extern void func_ov000_021b3608(void *, int);
typedef struct { int x,y,z; } Vec;
extern void func_ov000_021b3668(void *, Vec, int);
extern void func_ov000_021b3688(void *context, int mode);
extern int func_ov011_021cd63c(void);
void func_ov011_021cd690(int col) {
    struct State *s = &data_ov011_021d3f5c;
    int row;
    struct Bytes commands = data_ov011_021d314c;
    row = getRow();
    signed char *cmd = commands.v[row-1][col-1];
    int n = 0;
    int code;
    if (row == col) return;
    s->f218 = 0;
    s->f22c = 0;
    s->flags |= 0x20000;
    func_ov000_021b3608(&s->handle, 0x20);
    while ((code = *cmd) != 0) {
        int group;
        int index = n > 0;
        int step = 1;
        if (code < 0) {
            int count = 0;
            group = -1-code;
            while (data_ov011_021d31ca[group][count].x != -1) count++;
            step = -1;
            index = count - 1 - (index > 0);
        } else group = code - 1;
        while (data_ov011_021d31ca[group][index].x != -1 && index >= 0) {
            Vec pos;
            pos.x = data_ov011_021d31ca[group][index].x << 12;
            pos.y = data_ov011_021d31ca[group][index].y << 12;
            pos.z = 0;
            func_ov000_021b3668(s->handle,pos,0x1000);
            index += step;
        }
        cmd++;
        n++;
    }
    func_ov000_021b3688(s->handle, 1);
    s->f22c = func_ov011_021cd63c();
}
