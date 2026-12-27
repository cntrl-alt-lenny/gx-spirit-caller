extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsMonster(int id);
extern int Card_GetMaxCounters(int card);
extern int func_ov002_021b9e00(int player, int kind);

extern char data_ov002_022cf1a4[];
extern char data_ov002_022cf1ac[];

int Ov002_FitsSlotSpellCounterCapacity(void *unused0, int player, int kind)
{
    int who = Ov002_GetSlotCardId(player, kind);
    unsigned short v1;
    unsigned int v2;
    int a, b;

    if (who == 0) {
        return 0;
    }

    v1 = *(unsigned short *)(data_ov002_022cf1a4 + (player & 1) * 0x868 + kind * 20);
    if (v1 == 0) {
        return 0;
    }

    v2 = *(unsigned int *)(data_ov002_022cf1ac + (player & 1) * 0x868 + kind * 20);
    if ((v2 >> 6) & 1) {
        return 0;
    }

    if (Card_IsMonster(who)) {
        if (kind >= 5) {
            return 0;
        }
    }
    if (!Card_IsMonster(who)) {
        if (kind < 5) {
            return 0;
        }
    }

    a = func_ov002_021b9e00(player, kind);
    b = Card_GetMaxCounters(who);
    return (a < b) ? 1 : 0;
}
