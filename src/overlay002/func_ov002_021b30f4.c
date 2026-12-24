/* func_ov002_021b30f4: sibling of func_ov002_021b3058 (mode 1). */
struct g3f4 { int f0; char _a[24]; int f28; };
extern struct g3f4 gOv002_Battle;
extern unsigned short data_ov002_022cd4c2[];
extern int func_ov002_021b2ebc(int a, int b, int c, int d, int e, int f);
int func_ov002_021b30f4(int arg0, int arg1, int arg2) {
    int row = (arg0 == gOv002_Battle.f0 && arg1 == gOv002_Battle.f28) ? 0 : 1;
    unsigned short v = *(unsigned short *)((char *)data_ov002_022cd4c2 + row * 20);
    return func_ov002_021b2ebc(arg0, v, arg2, 1, 0, 0);
}
