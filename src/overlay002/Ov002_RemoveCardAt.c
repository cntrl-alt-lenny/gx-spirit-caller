extern int gOv002_Battle[];
extern char gOv002_SavedBattleSlots[];
extern char gOv002_SavedTargetSlot[];
extern char data_ov002_022cf16c[];
extern unsigned int data_ov002_022d016c[];
extern void *Ov002_GetCardWord(int player, int kind, int extra);
extern int func_ov002_021ba524(int player, int *p);
extern int Ov002_RemoveDeckCardByWord(int player, int *p);
extern int func_ov002_021c2bd4(int player, int *arg1);
extern int func_ov002_021c3150(int player, int *p);
extern int func_ov002_021c37f4(int player, int *p);
extern void func_ov002_021b229c(void *p);
extern void func_ov002_021b1e80(int a0, int a1);
extern void func_ov002_021ba9e8(void *p);

void Ov002_RemoveCardAt(int player, int kind, int extra) {
    void *p = Ov002_GetCardWord(player, kind, extra);
    int sum;
    switch (kind) {
    case 12:
        func_ov002_021ba524(player, p);
        return;
    case 13:
        Ov002_RemoveDeckCardByWord(player, p);
        return;
    case 14:
        func_ov002_021c2bd4(player, p);
        func_ov002_021b229c(p);
        return;
    case 15:
        func_ov002_021c3150(player, p);
        func_ov002_021b229c(p);
        return;
    case 11:
        func_ov002_021c37f4(player, p);
        return;
    }
    sum = kind + extra;
    if (sum > 10) {
        func_ov002_021ba9e8(player == gOv002_Battle[0] && kind == gOv002_Battle[7] ? gOv002_SavedBattleSlots : gOv002_SavedTargetSlot);
    } else {
        func_ov002_021b1e80(player, sum);
        func_ov002_021ba9e8(data_ov002_022cf16c + (player & 1) * 0x868 + 0x30 + sum * 0x14);
        data_ov002_022d016c[0x35] &= ~(1 << (extra + (kind + (player << 4))));
    }
}

