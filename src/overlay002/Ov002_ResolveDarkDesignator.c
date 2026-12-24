typedef unsigned short u16;
struct Self { u16 f0; u16 bit0:1; u16 rest:15; u16 f4; u16 f6; u16 f8; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce288;
extern char data_ov002_022cf16c[];
extern void func_ov002_021ae400(int a, int b);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_AddDeckCardToHand(int a, int b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void func_ov002_0226b054(int arg0);
int Ov002_ResolveDarkDesignator(struct Self *self) {
    int index;
    int id = self->f8;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        index = Ov002_FindInDeckById(1 - self->bit0, id);
        if (index < 0) {
            func_ov002_021ae400(self->bit0, 0xd);
            return 0x78;
        }
        Ov002_AddDeckCardToHand(1 - self->bit0, data_ov002_022cf16c + ((1 - self->bit0) & 1) * 0x868 + 0x260 + index * 4);
        return 0x64;
    case 0x78:
        func_ov002_0226b054(self->bit0);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(1 - self->bit0);
        return 0;
    }
    return 0;
}
