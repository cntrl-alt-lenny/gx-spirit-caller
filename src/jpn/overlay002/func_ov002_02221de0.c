typedef unsigned short u16;
typedef unsigned char u8;

extern int func_ov002_0223de48(void *p, int a, int b);
extern int func_ov002_0223dda4(void *p, int a);
extern int func_ov002_02257564(void *p, int a, int b);
extern int func_ov002_021de8e4(void *p, int a, int b);
extern int func_ov002_021de820(void *p, int a, int b);

int func_ov002_02221de0(void *p) {
    int v;
    int a, b;
    if (func_ov002_0223de48(p, 0, 0)) {
        v = func_ov002_0223dda4(p, 0);
        a = v & 0xff;
        b = ((u16)v >> 8) & 0xff;
        if (func_ov002_02257564(p, a, b)) {
            func_ov002_021de8e4(p, a, b);
        }
    }
    if (func_ov002_0223de48(p, 1, 0)) {
        v = func_ov002_0223dda4(p, 1);
        a = v & 0xff;
        b = ((u16)v >> 8) & 0xff;
        if (func_ov002_02257564(p, a, b)) {
            func_ov002_021de820(p, a, b);
        }
    }
    return 0;
}
