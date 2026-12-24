extern char data_ov002_022d008c[];
extern char data_ov002_022cf08c[];
extern int Ov002_CanStillEnterBattlePhase(int x);
extern int func_ov002_02259fb0(int player);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotEffectValue(int arg0, int arg1, int arg2);
extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_CountActiveCards(int id);
extern int func_ov002_021be1f8(int a0, int a1, int a2);
extern int func_ov002_021be2a4(int a0, int a1, int a2);
extern int Ov002_CanAttackMonster(int a0, int a1, int a2, int a3, int a4);

int func_ov002_02259ff8(int player) {
    int i, j;
    int other;
    char *row;
    if (*(int *)(data_ov002_022d008c + 0xcf8) != 3) {
        if (Ov002_CanStillEnterBattlePhase(player) == 0) return 1;
    }
    if (func_ov002_02259fb0(player) != 0) return 1;
    if (Ov002_SlotHasEffect(player, 11, 0x15ff) != 0) {
        int result;
        other = 1 - player;
        result = Ov002_GetSlotEffectValue(other, 11, 0x15ff);
        switch (result) {
        case -1:
        case 1:
            for (i = 0; i < 5; i++) {
                if (func_ov002_021be2a4(player, i, 1) != 0) {
                    for (j = 0; j <= 4; j++) {
                        if (Ov002_CanAttackMonster(player, i, other, j, 1) != 0) return 0;
                    }
                }
            }
            break;
        case 0:
            break;
        }
    }
    if (Ov002_SlotHasEffect(player, 11, 0x1669) != 0 ||
        Ov002_SlotHasEffect(player, 11, 0x14a6) != 0 ||
        Ov002_CountActiveCards(0x1443) != 0) {
        for (i = 0; i < 5; i++) {
            if (func_ov002_021be1f8(player, i, 1) != 0) return 0;
        }
    }
    for (i = 0; i < 5; i++) {
        if (Ov002_IsCardActiveAt(player, i, 0x16bf) != 0) {
            if (func_ov002_021be1f8(player, i, 1) != 0) return 0;
        }
    }
    row = data_ov002_022cf08c + (player & 1) * 0x868;
    other = 1 - player;
    for (i = 0; i < 5; i++, row += 0x14) {
        if (Ov002_IsCardActiveAt(player, i, 0x1a79) != 0 && *(int *)(row + 0x3c) != 0) {
            if (func_ov002_021be2a4(player, i, 1) != 0) {
                for (j = 0; j <= 4; j++) {
                    if (Ov002_CanAttackMonster(player, i, other, j, 1) != 0) return 0;
                }
            }
        }
    }
    return 1;
}

