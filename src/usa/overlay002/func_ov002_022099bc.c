typedef unsigned short u16;
struct Ov002Self { u16 f0; u16 b0:1; u16 rest:15; };
extern int func_ov002_021bbc24(int player, int attr);
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021e95b0(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021eb7d8(struct Ov002Self *self, int player, int idx);
extern int func_ov002_021bad9c(int player, int id, int except);
extern char data_ov002_022cf098[];
extern char data_ov002_022cf09c[];
extern char data_ov002_022d008c[];
int func_ov002_022099bc(struct Ov002Self *self) {
    if (!func_ov002_021bbc24(self->b0, 3) && !func_ov002_021bbc24(1-self->b0, 3)) return 0;
    if (!func_ov002_021bbc24(self->b0, 4) && !func_ov002_021bbc24(1-self->b0, 4)) return 0;
    if (!func_ov002_021bbc24(self->b0, 5) && !func_ov002_021bbc24(1-self->b0, 5)) return 0;
    if (!func_ov002_021bbc24(self->b0, 6) && !func_ov002_021bbc24(1-self->b0, 6)) return 0;
    if (func_ov002_02257790(self, func_ov002_021e95b0)) return 1;
    if (func_ov002_02257790(self, func_ov002_021eb7d8)) return 1;
    {
        int player = self->b0;
        int other = 1-player;
        if (*(int *)(data_ov002_022cf098 + (other & 1)*0x868)) return 1;
        if (*(unsigned int *)(data_ov002_022cf09c + (player & 1)*0x868) >= 2) {
            if (*(int *)(data_ov002_022d008c + 0xcf8) == 0 || func_ov002_021bad9c(other, 0x178b, -1) == 0) return 1;
        }
    }
    return 0;
}
