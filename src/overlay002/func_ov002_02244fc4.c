/* func_ov002_02244fc4: sibling of 022447d4 (different helper). */
struct F02244fc4Pool {
    int f0;
    int f4;
    char pad[0x18];
    int f20;
};

extern struct F02244fc4Pool gOv002_Battle;
extern void Ov002_AddTarget(int r0, int a, int b);

int func_ov002_02244fc4(int arg) {
    Ov002_AddTarget(arg, gOv002_Battle.f4, gOv002_Battle.f20);
    return 1;
}
