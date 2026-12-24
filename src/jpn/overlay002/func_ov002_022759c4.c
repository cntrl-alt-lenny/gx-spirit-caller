#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_IsZoneUsable(int player, int idx);
extern int func_ov002_02275770(int a0, int a1, int a2);
extern int func_ov002_02275848(int a0, int a1, int a2);
extern int func_ov002_02275924(int player, int arg1, int arg2);

int func_ov002_022759c4(int player, int arg1, int arg2) {
    int idx = arg1 + arg2;
    int i;
    unsigned short key;
    if (idx > 10) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cd220.count == 0) {
        if (Ov002_CountFreeMonsterZonesUncapped(player) == 0) {
            if (player != data_ov002_022cd220.player) return 0;
            if (idx > 4) return 0;
            if (Ov002_IsZoneUsable(player, idx) == 0) return 0;
        }
    } else {

        for (i = 0; i < data_ov002_022cd220.count; i++) {
            key = (unsigned char)player | ((unsigned char)idx << 8);
            if (key == data_ov002_022cd220.list[i]) return 0;
        }
    }
    switch (data_ov002_022cd220.card) {
    case 0x19a3: return func_ov002_02275770(player, arg1, arg2);
    case 0x19a4: return func_ov002_02275848(player, arg1, arg2);
    case 0x19c8: return func_ov002_02275924(player, arg1, arg2);
    default: return 0;
    }
}
