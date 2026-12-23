/* func_ov002_0226afe0: forward (arg1,arg2) as zero-extended u16 payload to the
 * command sink func_ov002_0226ac08 with kind 0x13. Pure tail-call shim.
 * The (u16) casts on the two int args produce the lsl#16;lsr#16 zext pairs;
 * the sink-pointer pool load is hoisted to the top (ldr ip; ...; bx ip). */
typedef unsigned short u16;
extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);
void func_ov002_0226afe0(int arg0, int arg1, int arg2) {
    func_ov002_0226ac08(arg0, 0x13, (u16)arg1, (u16)arg2);
}
