typedef struct { unsigned short flags, pos, card, arg; unsigned char pad[0x804]; int active; } State;
extern State data_ov002_022ce950;
extern void func_ov002_021b1f20(int a0, int a1, int a2, int a3, int a4);
extern void func_ov002_021b1fe8(int a0, int a1, int a2, int a3);
extern int func_ov002_0229ade0(int a, int b, int c, int d);

void Ov002_CommandAddSlotEffect(void) {
    int f = (data_ov002_022ce950.flags & 0x8000) ? 1 : 0;
    int t = data_ov002_022ce950.pos;
    int w = data_ov002_022ce950.card;
    int x = data_ov002_022ce950.arg;
    int lo = (unsigned char)t;
    int hi = (unsigned char)(t >> 8);
    int val = w & 0x7fff;
    if (w & 0x8000)
        func_ov002_021b1fe8(f + (lo << 1), hi, val, x);
    else
        func_ov002_021b1f20(f, lo, hi, val, x);
    func_ov002_0229ade0(0x24, 0, 0, 0);
    data_ov002_022ce950.active = 0;
}
