#include "game/ov002_areas.h"

typedef unsigned int u32;

extern char data_ov002_022cf16c[];
extern u32 data_ov002_022cf17c[];

extern int Card_IsMonster(u32 id);
extern int Card_GetDefenceOrUnknown(u32 id);
extern int Ov002_SlotHasEffectValue(u32 side, u32 slot, u32 effectId, u32 value);
extern void Ov002_AddToCardList(u32 player, u32 area, u32 sourceIndex);

typedef struct {
    u32 id : 13;
    u32 bit : 1;
    u32 mid : 8;
    u32 hi : 8;
    u32 rest : 2;
} Ent;

void Ov002_ListCardsForWitchOfTheBlackForest(int sideArg, int unused1, int unused2)
{
    u32 side = sideArg;
    u32 i = 0;
    u32 off = (side & 1) * 0x868;
    Ent *e;
    char *base;

    if (i >= *(u32 *)((char *)data_ov002_022cf17c + off)) {
        return;
    }
    base = data_ov002_022cf16c + off;
    e = (Ent *)(base + 0x260);
    do {
        if (Card_IsMonster(e->id) != 0 && Card_GetDefenceOrUnknown(e->id) <= 0x5dc) {
            if (Ov002_SlotHasEffectValue(side, PLAYER_EFFECTS, 0x12a1, e->hi * 2 + e->bit) == 0) {
                Ov002_AddToCardList(side, DECK, i);
            }
        }
        i++;
        e++;
    } while (i < *(u32 *)(base + 0x10));
}
