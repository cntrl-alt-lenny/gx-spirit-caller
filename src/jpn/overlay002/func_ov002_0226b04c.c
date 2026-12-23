/* func_ov002_0226b04c: forward (u16)arg1 to the command sink func_ov002_0226ac08
 * with kind 0xc and a zero payload tail (r3=0). Pure tail-call shim.
 * (Note: the EUR original is a single-u16 zext, NOT the byte-pack that the USA
 * port of this address uses.) */
typedef unsigned short u16;
extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);
void func_ov002_0226b04c(int arg0, int arg1) {
    func_ov002_0226ac08(arg0, 0xc, (u16)arg1, 0);
}
