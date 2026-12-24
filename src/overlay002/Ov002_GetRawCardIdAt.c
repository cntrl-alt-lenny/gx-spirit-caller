typedef struct { unsigned int value : 13; unsigned int rest : 19; } Card;
extern int gOv002_Battle[];
extern Card gOv002_SavedBattleSlots[];
extern Card gOv002_SavedTargetSlot[];
extern char data_ov002_022cf16c[];

int Ov002_GetRawCardIdAt(int player, int kind, int extra) {
    int sum;
    Card *p;
    switch (kind) {
    case 12:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + extra * 4 + 0x3a0))->value;
    case 13:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + extra * 4 + 0x260))->value;
    case 14:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + extra * 4 + 0x418))->value;
    case 15:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + extra * 4 + 0x5d0))->value;
    case 11:
        return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + extra * 4 + 0x120))->value;
    }
    sum = kind + extra;
    if (sum > 10) {
        if (player == gOv002_Battle[0] && kind == gOv002_Battle[7])
            p = gOv002_SavedBattleSlots;
        else
            p = gOv002_SavedTargetSlot;
        return p->value;
    }
    return ((Card *)(data_ov002_022cf16c + (player & 1) * 0x868 + sum * 0x14 + 0x30))->value;
}

