/* func_ov002_0226b258: forward (u16)slot to the command sink func_ov002_0226acf8
 * with kind 0x16 and a zero payload tail (r3=0). Pure tail-call shim. */
typedef unsigned short u16;
extern void func_ov002_0226acf8(int arg0, int arg1, unsigned short arg2, unsigned short arg3);
void func_ov002_0226b258(int player, int slot) {
    func_ov002_0226acf8(player, 0x16, (u16)slot, 0);
}
