#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForRevivableFusionMaterials(int player, int unusedEffectId, int filter) {
    int r;
    Ov002Node *tbl;
    u32 n;
    Ov002Player *base;

    n = DUEL.records[filter].chain;
    if (n == 0) {
        return;
    }
    base = &DUEL.players[player & 1];
    tbl = data_ov002_022d0570;
    do {
        Ov002Node *p = &tbl[n];
        n = p->next;
        if (p->kind < FIRST_LINK_KIND && p->effectId == POLYMERIZATION) {
            r = Ov002_FindInGrave(player, p->value);
            if (r >= 0) {
                if (func_ov002_021c3304(player, player, r) != 0) {
                    if ((base->grave[r].unk15) != 0) {
                        Ov002_AddToCardList(player, GRAVE, r);
                    }
                }
            }
        }
    } while (n != 0);
}
