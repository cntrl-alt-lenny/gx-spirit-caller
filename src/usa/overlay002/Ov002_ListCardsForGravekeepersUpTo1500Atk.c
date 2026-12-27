#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsGravekeeper(int id);
extern int func_ov002_021ca360(int a, int b);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForGravekeepersUpTo1500Atk(int arg0, int unused1, int unused2) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *s;

    if (i < data_ov002_022cf08c.players[arg0 & 1].deckCount) {
        s = &data_ov002_022cf08c.players[arg0 & 1];
        p = s->deck;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 0x5dc &&
                Card_IsGravekeeper(id) != 0 && func_ov002_021ca360(arg0, id) != 0) {
                if (Ov002_SlotHasEffectValue(arg0, PLAYER_EFFECTS, 0x12a1, p->index * 2 +
                        p->player) == 0) {
                    Ov002_AddToCardList(arg0, DECK, i);
                }
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
}
