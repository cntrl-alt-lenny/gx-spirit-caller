typedef unsigned short u16;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern void func_ov002_021d7b2c(void *a, void *b, void *c);
extern int func_ov002_021dec2c(int a, int b);
extern int func_ov002_0225761c(void *self);
int func_ov002_0223243c(struct Self *self) {
    int side;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_021dec2c((int)self, func_ov002_0225761c(self));
        return 0x7f;
    case 0x7f:
        side = self->side;
        if (*(int *)(data_ov002_022cf098 + (side & 1) * 0x868)) {
            func_ov002_021d7b2c((void *)side, data_ov002_022cf08c + (side & 1) * 0x868 + 0x120, (void *)0);
            return 0x7f;
        }
        side = 1 - side;
        if (*(int *)(data_ov002_022cf098 + (side & 1) * 0x868)) {
            func_ov002_021d7b2c((void *)side, data_ov002_022cf08c + (side & 1) * 0x868 + 0x120, (void *)1);
            return 0x7f;
        }
        return 0;
    }
    return 0;
}
