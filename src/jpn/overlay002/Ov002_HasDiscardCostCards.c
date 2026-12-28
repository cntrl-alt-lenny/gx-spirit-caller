#include "ov002_core.h"
extern int Ov002_HasHandCostByCategory(int player, int remaining, int excluded, int kind);
/* Asks Ov002_HasHandCostByCategory with category 0, with 1 for monstersOnly or with 7 for
 * spellsOnly, which wins over it. */
int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly) {
    int v = 0;
    if (monstersOnly) v = 1;
    if (spellsOnly) v = 7;
    return Ov002_HasHandCostByCategory(player, count, excludedCopy, v);
}
