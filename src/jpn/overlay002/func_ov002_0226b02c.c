/* func_ov002_0226b02c: send command 11 for the other player. */
typedef unsigned short u16;

extern void func_ov002_0226ac08(int player, int command, u16 a, u16 b);

void func_ov002_0226b02c(int player, int a) {
    func_ov002_0226ac08(1 - player, 11, a, 0);
}
