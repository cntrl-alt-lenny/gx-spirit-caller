#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf09c[];
extern char data_ov002_022cf0a4[];
extern int Card_HasSameName(int first, int second);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

void Ov002_ListCardsForSameNameDeckOrExtra(int player, int unusedEffectId, int filter) {
    u32 playerOffset = (player & 1) * (int)sizeof(Ov002Player);
    u32 i = 0;
    Ov002CardWord *p;
    char *base;

    if (i < *(u32 *)(data_ov002_022cf09c + playerOffset)) {
        base = ((char *)&DUEL) + playerOffset;
        p = (Ov002CardWord *)(base + 0x260);
        do {
            if (Card_HasSameName(filter, p->id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE, p->index *
                        2 +
                        p->player) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
            }
            i++;
            p++;
        } while (i < *(u32 *)(base + 0x10));
    }
    {
        Ov002CardWord *q;
        char *base2;
        i = 0;
        if (i < *(u32 *)(data_ov002_022cf0a4 + playerOffset)) {
            base2 = ((char *)&DUEL) + playerOffset;
            q = (Ov002CardWord *)(base2 + 0x3a0);
            do {
                if (Card_HasSameName(filter, q->id) != 0) {
                    Ov002_AddToCardList(player, EXTRA_DECK, i);
                }
                i++;
                q++;
            } while (i < *(u32 *)(base2 + 0x18));
        }
    }
}
