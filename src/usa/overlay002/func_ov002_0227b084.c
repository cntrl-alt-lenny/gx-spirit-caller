extern char data_ov002_022cf08c[];
extern int func_ov002_0227afc8(int player, int count, int mode);
extern int func_ov002_02280a64(int player, int other, int except, int attack, int defense);
extern int Ov002_CountMonsters(int arg0);
extern int func_ov002_0228119c(int arg0, int arg1);
extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountSetSpellTraps(int player);
extern int Ov002_CountInHandByType(int arg0, int arg1);

int func_ov002_0227b084(int player, int attack, int defense)
{
    int margin;
    int diff;
    int other = 1 - player;
    int max = func_ov002_0227afc8(other, -1, 0);
    int a = func_ov002_02280a64(player, player, -1, 1, 0);
    int b = func_ov002_02280a64(player, player, -1, 0, 1);
    margin = 100;
    if (Ov002_CountMonsters(other) == 0 &&
        *(int *)(data_ov002_022cf08c + (other & 1) * 0x868) <= func_ov002_0228119c(player, player) &&
        Ov002_CanStillEnterBattlePhase(player) != 0) {
        if (attack > 0)
            return 0;
    }
    if (attack == 0)
        return 1;
    if (Ov002_CountActiveCardsOf(player, 0x13f9, -1) != 0)
        return 0;
    if (max <= 1500)
        max = 1500;
    diff = max - attack;
    if (diff >= 1000)
        return 1;
    if (Ov002_CountSetSpellTraps(player) != 0) {
        if (Ov002_CountInHandByType(player, 22) != 0)
            margin = 300;
    }
    if (Ov002_CountActiveCardsOf(other, 0x130c, -1) != 0)
        margin = 0;
    if (attack >= defense) {
        if (diff <= margin && *(int *)(data_ov002_022cf08c + (player & 1) * 0x868) > margin)
            return 0;
    } else {
        if (attack >= max && attack >= 1700)
            return 0;
        if (a <= b)
            a = b;
        if (defense >= a && defense > 1500)
            return 1;
    }
    if (attack >= max)
        return 0;
    if (diff > margin)
        return 1;
    return -1;
}



