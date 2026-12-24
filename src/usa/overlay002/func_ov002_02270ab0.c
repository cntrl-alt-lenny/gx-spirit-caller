#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_IsZoneUsable(int a, int b);
extern int func_ov002_022706c8(int a, int b, int c);
int func_ov002_02270ab0(int player, int a, int b) {
    int sum = a + b;
    int i;
    unsigned short key;
    if (sum > 4) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[sum].card.id == 0) return 0;
    if (data_ov002_022cd220.count == 0) {
        if (Ov002_CountFreeMonsterZones(data_ov002_022cd220.player) == 0) {
            if (player != data_ov002_022cd220.player) return 0;
            if (Ov002_IsZoneUsable(player, sum) == 0) return 0;
        }
    } else {

        for (i = 0; i < data_ov002_022cd220.count; i++) {
            key = (unsigned char)player | ((unsigned char)sum << 8);
            if (key == data_ov002_022cd220.list[i]) return 0;
        }
    }
    return func_ov002_022706c8(player, a, b);
}
