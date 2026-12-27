#include "game/ov002_areas.h"

typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short kind:5;
    unsigned short rest:10;
} Card;
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0cc[];
extern int Card_IsMonster(int id);
extern int Card_IsDestinyHero(int id);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int func_ov002_021b58d0(Card *self);
extern int Ov002_IsTrapMonster(int a0, int a1);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveMonstersWithFlag18Of(int player, int want);
int func_ov002_021c1fa4(Card *card, int side, int slot, int check)
{
    int id;
    int valid = 1;
    int off, pos;
    int inRange = 0;
    if (card->kind >= 5 && card->kind <= 10) inRange = 1;
    if (inRange == 0) {
        if (Card_IsMonster(card->id) != 0) valid = 0;
    }
    if (card->id == 0) return 1;
    off = (side & 1) * 0x868;
    pos = slot * 0x14;
    if (*(unsigned short *)(data_ov002_022cf0c4 + off + pos) != 0) {
        id = Ov002_GetSlotCardId(side, slot);
        switch (id) {
        case 0x150c:
            if (!((*(unsigned int *)(data_ov002_022cf0cc + off + pos) >> 6) & 1)) {
                if (slot >= 5) {
                    if (Ov002_GetEquippedSlot(side, slot) != 0xffff) return 0;
                }
            }
            break;
        case 0x1645:
            if (!((*(unsigned int *)(data_ov002_022cf0cc + off + pos) >> 6) & 1)) {
                if (slot <= 4 && valid != 0) return 0;
            }
            break;
        }
        if (Ov002_SlotHasEffect(side, slot, 0x1a5c) != 0) return 0;
        if (check != 0 && slot <= 4) {
            if (Ov002_CountEffectiveSlotLinksById(side, slot, 0x150a) != 0) {
                int flags = func_ov002_021b58d0(card);
                if (Ov002_IsTrapMonster(side, slot) == 0 || flags == 0 || (flags & 2)) return 0;
            }
        }
        if (Card_IsDestinyHero(id) != 0) {
            if (Ov002_CountActiveMonstersWithFlag18Of(side, 0x1a05) != 0) return 0;
        }
    } else {
        if (slot >= 5) {
            if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, 0x153c) != 0) return 0;
        }
    }
    return 1;
}






