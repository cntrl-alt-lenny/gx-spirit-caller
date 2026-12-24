extern int data_ov002_022cd628[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c2[];
extern int func_ov002_0227b28c(int, int);
extern int Ov002_CanChangeBattlePosition(int, int);
extern int Ov002_CanFlipSummon(int a, int b);
extern void func_ov002_0227aaac(int, int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_QueueChangePosition(int, int, int, int, int, int);
int func_ov002_0229968c(int a, int b, int c)
{
    int mode = -1;
    if (c == 0) {
        if (data_ov002_022cd628[b] != 0) mode = 0;
    }
    if (mode == -1) mode = func_ov002_0227b28c(a,b);
    if (Ov002_CanChangeBattlePosition(a,b) == 0) return 0;
    if (mode == 0) {
        if (*(unsigned short *)(data_ov002_022cf0c4 + (a & 1) * 0x868 + b * 0x14) == 0) {
            if (Ov002_CanFlipSummon(a,b) != 0) {
                func_ov002_0227aaac(a,b);
                return 1;
            }
        } else {
            if (*(unsigned short *)(data_ov002_022cf0c2 + (a & 1) * 0x868 + b * 0x14) != 0) {
                if (Ov002_CountActiveCards(0x17a6) != 0) {
                    if (Ov002_GetSlotLevel(a,b) >= 4) return 0;
                }
                Ov002_QueueChangePosition(a,b,0,0,0,0);
                return 1;
            }
        }
    } else if (mode == 1) {
        if (*(unsigned short *)(data_ov002_022cf0c2 + (a & 1) * 0x868 + b * 0x14) == 0) {
            if (Ov002_CountActiveCards(0x15fb) != 0) return 0;
            if (Ov002_CountActiveCards(0x197b) != 0) {
                if (Ov002_GetSlotLevel(a,b) <= 3) return 0;
            }
            Ov002_QueueChangePosition(a,b,0,0,0,0);
            return 1;
        }
    }
    return 0;
}

