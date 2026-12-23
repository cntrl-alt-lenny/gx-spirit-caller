/* func_ov002_0226af00: send command 9 with two 16-bit values. */
typedef unsigned short u16;

extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226af00(int arg0, u16 arg1, int arg2) {
    func_ov002_0226ac08(arg0, 9, arg1, (u16)arg2);
}
