#include "../game/ov002_duel.h"

struct SA0 {
    u16 val0;
    u16 bit0 : 1;
    u16 field1_5 : 5;
};

extern int func_ov002_021c22cc(int player, int index);
extern int Ov002_IsZoneUsable(int side, int slot);
extern int Ov002_CountFreeMonsterZonesFor(int unused_a, int b);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_CanActivateRedEyesBChick(struct SA0 *a0) {
    unsigned int i;
    if (func_ov002_021c22cc(a0->bit0, a0->field1_5) == 0) return 0;
    if (Ov002_CountFreeMonsterZonesFor((int)a0, a0->bit0) == 0) {
        if (Ov002_IsZoneUsable(a0->bit0, a0->field1_5) == 0) return 0;
    }
    if (Ov002_CanSpecialSummon(a0->bit0) == 0) return 0;
    i = 0;
    if (i < data_ov002_022cf08c.players[a0->bit0 & 1].handCount) {
        do {
            if (Ov002_CountListableCards(a0->bit0, a0->val0, i) != 0) return 1;
            i++;
        } while (i < data_ov002_022cf08c.players[a0->bit0 & 1].handCount);
    }
    return 0;
}
