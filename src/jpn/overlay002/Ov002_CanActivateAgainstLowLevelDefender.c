struct g3f4 { int f0; int f4; int f8; char _a[20]; int f32; };
extern struct g3f4 gOv002_Battle;
extern char gOv002_Duel_SlotActive[];
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_CanActivateAgainstLowLevelDefender(void) {
    int self;
    int idx;
    if (gOv002_Battle.f8 != 0) {
        return 0;
    }
    self = gOv002_Battle.f4;
    idx = gOv002_Battle.f32;
    if (*(unsigned short *)(gOv002_Duel_SlotActive + (self & 1) * 0x868 + idx * 20) == 0) {
        return 0;
    }
    return Ov002_GetSlotLevel(self, idx) <= 3;
}
