#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestDiscardAsCost(int player, int count, int monstersOnly, int spellsOnly) {
    int category = 0;

    if (monstersOnly != 0) {
        category = 1;
    }
    if (spellsOnly != 0) {
        category = 7;
    }
    Ov002_RequestDiscardCostByCategory(player, count, category);
}
