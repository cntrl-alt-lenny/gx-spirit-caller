#include "../game/ov002_duel.h"

struct S {
    char pad[0x69c];
    int f69c, f6a0, f6a4, ambiguousMatches, f6ac, f6b0;
    int materialCodes[5];
};
extern struct S data_ov002_022ce1a8;
extern int data_ov002_022ce85c[];

extern int Ov002_SlotMatchesFusionRequirement(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsFusionSubstitute(int card);
int Ov002_MatchFusionMaterialSlot(int player, int slot, int use)
{
    int i;
    int last = -1;
    int count = 0;
    int extra = 0;
    int key = data_ov002_022ce1a8.f69c;
    int n = data_ov002_022ce1a8.f6a4;
    int value;
    Ov002Slot *p;
    if (key == 0x1a4e && use == 2) {
        n = 2;
        data_ov002_022ce1a8.materialCodes[1] = 7;
    }
    for (i = 0; i < n; i++) {
        value = data_ov002_022ce1a8.materialCodes[i];
        if (Ov002_SlotMatchesFusionRequirement(value, player, slot)) {
            last = i;
            count++;
        } else if (value > 0x14 && data_ov002_022ce1a8.f6b0 == 0) {
            if (Card_IsFusionSubstitute(Ov002_GetSlotCardId(player, slot))) {
                p = &data_ov002_022cf08c.players[player & 1].slots[slot];
                if (((p->flags >> 6) & 1) == 0) {
                    last = i;
                    count++;
                    extra++;
                }
            }
        }
    }
    if (count != 0) {
        if (use != 0) {
            if (count > 1) {
                data_ov002_022ce1a8.ambiguousMatches++;
                if (count == extra) data_ov002_022ce1a8.f6b0 = 1;
            } else {
                data_ov002_022ce85c[last] = 0;
                if (extra != 0) data_ov002_022ce1a8.f6b0 = 1;
            }
        }
        return 1;
    }
    return 0;
}
