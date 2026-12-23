extern struct {
    char pad[0x2a4];
    unsigned int low : 5;
    unsigned int value : 4;
    unsigned int high : 23;
} data_ov011_021d3f20;
extern struct Work {
    char pad[0x1fc];
    int x, y;
} data_ov011_021d3f5c;
extern int func_0201b730(void);
extern void func_ov011_021cd018(int, int, int, int, int *, int, int, int);
void func_ov011_021cd4b0(void) {
    struct Work *base = &data_ov011_021d3f5c;
    int flags;
    int pos[2];
    if (data_ov011_021d3f20.value != 2) return;
    flags = func_0201b730();
    pos[0] = 0x56000 - base->x;
    pos[1] = 0x14c000 - base->y;
    if (flags & 0x2000) {
        func_ov011_021cd018(7, -1, 2, 0x1b, pos, 0, 0, 0);
    }
    if (flags & 0x4000) {
        func_ov011_021cd018(6, -1, 2, 0x1b, pos, 0, 0, 0);
    }
}


