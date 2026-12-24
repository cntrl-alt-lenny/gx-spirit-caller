typedef struct { unsigned int id : 13; unsigned int rest : 19; } Obj;
typedef struct S { int pad0[2]; int f8; int fc; int f10; int pad14[8]; int f34; } S;
extern int Ov002_GetSlotCardId(int self, int playerRow);
extern int Ov002_GetBattleCardIdBeforeAliases(Obj *p);
extern int func_ov002_021badb0(S *p);
extern unsigned char data_ov002_022cf16c[];
extern unsigned char data_ov002_022d016c[];
extern int gOv002_Battle[];
extern Obj gOv002_SavedBattleSlots;
extern Obj gOv002_SavedTargetSlot;
extern S gOv002_BattleSides[];
int Ov002_CountActiveAttackMonstersWithBattle(int self, int id) {
    int i;
    int count = 0;
    unsigned char *row = data_ov002_022cf16c + (self & 1) * 0x868;
    int bit = self << 4;
    for (i = 0; i < 5; i++, row += 0x14, bit++) {
        int check = Ov002_GetSlotCardId(self, i);
        if (check == id && *(unsigned short *)(row + 0x36) == 0) {
            unsigned int flags = *(unsigned int *)(row + 0x40);
            unsigned short active = *(unsigned short *)(row + 0x38);
            if ((active & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) != 0) {
                if ((*(unsigned int *)(data_ov002_022d016c + 0xd4) & (1 << bit)) == 0)
                    count++;
            }
        }
    }
    if (*(unsigned int *)(data_ov002_022d016c + 0xd0) & 1) {
        if (self == gOv002_Battle[0] && id == Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedBattleSlots) && *(unsigned short *)((unsigned char *)gOv002_Battle + 0xca) == 0) {
            if (func_ov002_021badb0(&gOv002_BattleSides[gOv002_Battle[0]]) != 0)
                count++;
        }
        if (self == gOv002_Battle[1] && id == Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedTargetSlot) && *(unsigned short *)((unsigned char *)gOv002_Battle + 0xde) == 0) {
            if (func_ov002_021badb0(&gOv002_BattleSides[1 - gOv002_Battle[0]]) != 0)
                count++;
        }
    }
    return count;
}


