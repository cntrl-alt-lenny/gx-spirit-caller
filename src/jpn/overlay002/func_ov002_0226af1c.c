/* func_ov002_0226af1c: send command 9 with a value and two bytes packed into one halfword. */
typedef unsigned char u8;
typedef unsigned short u16;

extern void func_ov002_0226ac08(int player, int command, u16 a, u16 b);

void func_ov002_0226af1c(int player, u16 a, int high, int low) {
    func_ov002_0226ac08(player, 9, a, (u8)low | ((u8)high << 8));
}
