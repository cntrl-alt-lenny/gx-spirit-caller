/* func_ov002_0226b11c: send command 11 for the other player. */
typedef unsigned short u16;

extern void func_ov002_0226acf8(int player, int command, u16 a, u16 b);

void func_ov002_0226b11c(int player, int a) {
    func_ov002_0226acf8(1 - player, 11, a, 0);
}
