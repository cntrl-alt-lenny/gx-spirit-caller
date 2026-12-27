#include "game/ov002_areas.h"

extern char data_ov002_022cf16c[];
extern char data_ov002_022cf17c[];
extern int Card_IsMonster(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
struct Slot { unsigned id:13; unsigned lo:1; unsigned pad:8; unsigned hi:8; unsigned pad2:2; };
void Ov002_ListCardsForFoolishBurial(int player, int unused1, int unused2) {
    int side = player & 1;
    unsigned idx = 0;
    if (*(unsigned *)((unsigned)data_ov002_022cf17c + side * 0x868) > idx) {
        struct Slot *row = (struct Slot *)((unsigned)data_ov002_022cf16c + side * 0x868 + 0x260);
        char *base = (char *)((unsigned)data_ov002_022cf16c + side * 0x868);
        do {
            if (Card_IsMonster(row->id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, row->hi * 2 +
                        row->lo) == 0) {
                    Ov002_AddToCardList(player, DECK, idx);
                }
            }
            idx++;
            row++;
        } while (idx < *(unsigned *)(base + 0x10));
    }
}




