struct Ov002Self;
struct Slot { unsigned int id : 13; unsigned int rest : 19; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern int func_ov002_0223de48(struct Ov002Self *, int, int *);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021de3e8(struct Ov002Self *self, int player, int idx);
extern void func_ov002_021d6624(int arg0, int arg1, int arg2);
extern void func_ov002_021df618(int arg0, int arg1);
extern void func_ov002_021e2a2c(int arg0);
int func_ov002_022114dc(struct Ov002Self *self) {
    int packed;
    int player, idx;
    int id;
    int sideoff, slotoff;
    if (func_ov002_0223de48(self, 0, &packed)) {
        player = (unsigned char)packed;
        idx = (unsigned char)((unsigned short)packed >> 8);
        sideoff = (player & 1) * 0x868;
        slotoff = idx * 20;
        id = ((struct Slot *)((int)(data_ov002_022cf08c + sideoff) + slotoff + 0x30))->id;
        if (id) {
            if (*(unsigned short *)(data_ov002_022cf0c4 + sideoff + slotoff)) {
                if (func_ov002_02257564((int)self, player, idx))
                    func_ov002_021de3e8(self, player, idx);
                return 0;
            }
            func_ov002_021d6624(player, idx, 1);
            func_ov002_021df618(player, id);
            func_ov002_021e2a2c(30);
            *(unsigned short *)(data_ov002_022cf0c4 + sideoff + slotoff) = 1;
            id = func_ov002_02257564((int)self, player, idx);
            *(unsigned short *)(data_ov002_022cf0c4 + sideoff + slotoff) = 0;
            if (id) {
                if (func_ov002_021de3e8(self, player, idx))
                    return 0;
            }
            func_ov002_021d6624(player, idx, 0);
        }
    }
    return 0;
}





