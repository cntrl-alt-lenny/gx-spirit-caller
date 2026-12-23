typedef unsigned short u16;
extern void func_ov002_0226acf8(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226ada4(int arg0, int arg1, int arg2, int arg3) {
    u16 flags = 0;
    if (arg1 == 0) return;
    if (arg2 == 1) flags |= 1;
    if (arg3 != 0) flags |= 2;
    if (arg2 == 8) flags |= 4;
    if (arg2 == 7) flags |= 8;
    func_ov002_0226acf8(arg0, 1, (u16)arg1, flags);
}
