extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CountActiveCards(int a);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanTribute(int player, int owner, int slot);
extern int Ov002_IsZoneUsable(int player, int slot);
typedef struct { int values[3]; } Ids;
extern Ids data_ov002_022c85ec;
extern unsigned char data_ov002_022cf16c[];

int func_ov002_0226dd10(int player)
{
    int count = Ov002_CountFreeMonsterZones(player);
    Ids ids = data_ov002_022c85ec;
    int found;
    int other;
    int j;
    unsigned char *p;
    int id;
    int k;
    int i;
    int offset;
    if (Ov002_CountActiveCards(0x13f2) > 0) return 0;
    other = 1 - player;
    offset = (other & 1) * 0x868;
    for (i = 0; i < 3; i++) {
        id = ids.values[i];
        found = 0;
        for (j = 0; j <= 4; j++) {
            if (id == Ov002_GetSlotCardId(player, j) && Ov002_CanTribute(player, player, j)) {
                found = 1;
                if (Ov002_IsZoneUsable(player, j)) count++;
            }
        }
        p = data_ov002_022cf16c + offset;
        for (k = 0; k <= 4; p += 0x14, k++) {
            if (id == Ov002_GetSlotCardId(other, k) && Ov002_CanTribute(player, other, k) &&
                *(unsigned short *)(p + 0x38)) {
                found = 1;
                break;
            }
        }
        if (!(found | Ov002_CountInHand(player, (unsigned short)id))) return 0;
    }
    return count != 0;
}








