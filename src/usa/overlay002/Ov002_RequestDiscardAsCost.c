#include "game/types.h"
#include "../game/ov002_request.h"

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
