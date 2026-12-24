#include "../game/ov002_selection.h"

extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanTributeForSummon(int a, int b, int c);
extern int Ov002_CanTribute(int a, int b, int c);
int func_ov002_022712b8(int player, int a, int b) {
    int sum = a + b;
    int i;
    unsigned short pair;
    int card;
    if (sum > 4) return 0;
    if (data_ov002_022cd220.flag1) {
        if (Ov002_CanTribute(data_ov002_022cd220.player, player, sum) == 0) return 0;
    } else {
        if (Ov002_CanTributeForSummon(data_ov002_022cd220.player, player, sum) == 0) return 0;
    }
    if (data_ov002_022cd220.count == 0) {
        card = Ov002_GetSlotCardId(player, sum);
        switch (card) {
        case 0x13e5: case 0x13e7: return 0x800;
        default: return 0;
        }
    }
    for (i = 0; i < data_ov002_022cd220.count; i++) {
        pair = (unsigned char)player | ((unsigned char)sum << 8);
        if (pair == data_ov002_022cd220.list[i]) return 0;
    }
    if (Ov002_CountFreeMonsterZones(data_ov002_022cd220.player) == 0) {
        if ((data_ov002_022cd220.list[0] & 0xff) != data_ov002_022cd220.player ||
            Ov002_IsZoneUsable(data_ov002_022cd220.list[0] & 0xff, (data_ov002_022cd220.list[0] >> 8) & 0xff) == 0) {
            if (player != data_ov002_022cd220.player || Ov002_IsZoneUsable(player, sum) == 0) return 0;
        }
    }
    return 0x800;
}
