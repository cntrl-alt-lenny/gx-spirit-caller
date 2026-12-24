union Flags {
    unsigned short raw;
    struct { unsigned short player : 1; } bits;
};
struct Self { unsigned short pad; union Flags flags; char pad4[16]; void *p; };
struct State { int pad; int player; int busy; char padc[20]; int row; };
extern struct State gOv002_Battle;
extern char data_ov002_022cf0c4[];
extern int Ov002_IsNormalMonsterInSlot(int arg0, int arg1);
int Ov002_CanActivateJustiBreak(struct Self *self) {
    int player, row;
    if ((unsigned)(self->flags.raw << 20) >> 26 == 0x12 && self->p != 0) {
        player = gOv002_Battle.player;
        row = gOv002_Battle.row;
        if (player == self->flags.bits.player && gOv002_Battle.busy == 0) {
            if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + row * 20) != 0) {
                if (Ov002_IsNormalMonsterInSlot(player, row) != 0) return 1;
            }
        }
    }
    return 0;
}
