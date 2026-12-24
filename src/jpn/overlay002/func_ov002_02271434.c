#include "../game/ov002_selection.h"

extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanTribute(int self, int player, int slot);
int func_ov002_02271434(int player, int a, int b) {
    int sum = a + b;
    int i;
    unsigned short pair;
    if (sum > 4) return 0;
    if (player != 1 - data_ov002_022cd220.player) return 0;
    if (Ov002_CanTribute(player, player, sum) == 0) return 0;
    if (data_ov002_022cd220.count == 0) {
        if (Ov002_CountFreeMonsterZones(1 - data_ov002_022cd220.player) == 0) {
            if (Ov002_IsZoneUsable(player, sum) == 0) return 0;
        }
    } else {
        for (i = 0; i < data_ov002_022cd220.count; i++) {
            pair = (unsigned char)player | ((unsigned char)sum << 8);
            if (pair == data_ov002_022cd220.list[i]) return 0;
        }
    }
    return 0x800;
}
