typedef unsigned short u16;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; u16 f4; u16 f6; u16 f8; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021ba1b4(int player, int arg1);
/* The original call supplies only two arguments to the four-parameter thunk. */
extern int func_ov002_021d8198();
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_0226af64(int arg0);
int func_ov002_02224c04(struct Self *self) {
    int index;
    int id = self->f8;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        index = func_ov002_021ba1b4(1 - self->bit0, id);
        if (index < 0) {
            func_ov002_021ae320(self->bit0, 0xd);
            return 0x78;
        }
        func_ov002_021d8198(1 - self->bit0, data_ov002_022cf08c + ((1 - self->bit0) & 1) * 0x868 + 0x260 + index * 4);
        return 0x64;
    case 0x78:
        func_ov002_0226af64(self->bit0);
        return 0x64;
    case 0x64:
        func_ov002_021e277c(1 - self->bit0);
        return 0;
    }
    return 0;
}
