#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_IsMonster(int id);
extern int Card_GetLevel(int id);
extern int func_ov002_021ca440(int player, int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

struct Ov002Slot260 {
    unsigned id : 13;
    unsigned flag : 1;
    unsigned _pad0 : 8;
    unsigned val : 8;
    unsigned _pad1 : 2;
};

void Ov002_ListCardsForSerpentinePrincess(int player, int unused1, int unused2) {
    int b0;
    unsigned int idx;
    unsigned int cnt;
    b0 = player & 1;
    idx = 0;
    cnt = *(unsigned int *)((char *)data_ov002_022cf17c + b0 * 0x868);
    if (cnt > idx) {
        int id;
        struct Ov002Slot260 *row = (struct Ov002Slot260 *)((char *)data_ov002_022cf16c + b0 * 0x868 + 0x260);
        char *base = (char *)data_ov002_022cf16c + b0 * 0x868;
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Card_GetLevel(id) <= 3) {
                    if (func_ov002_021ca440(player, id) != 0) {
                        if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, row->val * 2 +
                                row->flag) == 0) {
                            Ov002_AddToCardList(player, DECK, idx);
                        }
                    }
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x10));
    }
}
