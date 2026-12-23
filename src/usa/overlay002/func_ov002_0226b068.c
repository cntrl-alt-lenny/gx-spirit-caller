/* func_ov002_0226b068: forward (u16)arg1 to the command sink func_ov002_0226ac08
 * with kind 0xd and a zero payload tail (r3=0). Pure tail-call shim. */
typedef unsigned short u16;
extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);
void func_ov002_0226b068(int arg0, int arg1) {
    func_ov002_0226ac08(arg0, 0xd, (u16)arg1, 0);
}
