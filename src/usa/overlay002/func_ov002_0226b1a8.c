/* func_ov002_0226b1a8: forward (arg1,arg2) as zero-extended u16 payload to the
 * command sink func_ov002_0226ac08 with kind 0x17. Pure tail-call shim. */
typedef unsigned short u16;
extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);
void func_ov002_0226b1a8(int arg0, int arg1, int arg2) {
    func_ov002_0226ac08(arg0, 0x17, (u16)arg1, (u16)arg2);
}
