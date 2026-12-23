extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226ad60(int r0, int r1, int r2) {
    unsigned short flags = 0;
    if (r2 == 1) {
        flags |= 1;
    }
    if (r2 == 8) {
        flags |= 4;
    }
    if (r2 == 7) {
        flags |= 8;
    }
    flags |= 0x10;
    func_ov002_0226ac08(r0, 2, r1, flags);
}
