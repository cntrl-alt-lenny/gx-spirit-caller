extern int gOv002_Battle[];
extern char gOv002_SavedBattleSlots[];
extern char gOv002_SavedTargetSlot[];
extern char data_ov002_022cf08c[];

void *Ov002_GetCardWord(int player, int kind, int extra) {
    int sum;
    switch (kind) {
    case 12:
        return data_ov002_022cf08c + (player & 1) * 0x868 + 0x3a0 + extra * 4;
    case 13:
        return data_ov002_022cf08c + (player & 1) * 0x868 + 0x260 + extra * 4;
    case 14:
        return data_ov002_022cf08c + (player & 1) * 0x868 + 0x418 + extra * 4;
    case 15:
        return data_ov002_022cf08c + (player & 1) * 0x868 + 0x5d0 + extra * 4;
    case 11:
        return data_ov002_022cf08c + (player & 1) * 0x868 + 0x120 + extra * 4;
    }
    sum = kind + extra;
    if (sum > 10) {
        if (player == gOv002_Battle[0] && kind == gOv002_Battle[7])
            return gOv002_SavedBattleSlots;
        else
            return gOv002_SavedTargetSlot;
    }
    return data_ov002_022cf08c + (player & 1) * 0x868 + 0x30 + sum * 0x14;
}
