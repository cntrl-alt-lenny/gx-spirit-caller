#include "game/ov002_effect_steps.h"

extern int func_02030808(int id);
extern int func_02030b84(int);
extern int func_ov002_021ca3f0(int, int);

void Ov002_ListCardsForDirectFusionSummons(int player, int unusedEffectId, int unusedFilter) {
    u32 side = player & 1;
    u32 i = 0;

    if (DUEL.players[side].extraCount > i) {
        Ov002CardWord *row;
        row = DUEL.players[side].extra;
        do {
            int id = row->id;
            if (func_02030808(id) && func_02030b84(id) && func_ov002_021ca3f0(player, id)) {
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            }
            i++;
            row++;
        } while (i < DUEL.players[side].extraCount);
    }
}
