#include "../game/ov002_summon.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CountSpellTrapsBelowCounterLimit(int player, int cardId);

int Ov002_CanUseBigEvolutionPill(int player, int copy) {
    if (Ov002_CountFreeMonsterZones(player) != 0 && Ov002_GetHandCardLevel(player, copy) >= 5) {
        return Ov002_CountSpellTrapsBelowCounterLimit(player, BIG_EVOLUTION_PILL) > 0;
    }
    return 0;
}
