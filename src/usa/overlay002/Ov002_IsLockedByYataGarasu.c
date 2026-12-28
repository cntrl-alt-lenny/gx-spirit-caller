#include "game/ov002_areas.h"

/* Ov002_IsLockedByYataGarasu: chain of independent gate checks on player `a`,
 * then (if the Ov002_CountInHand fast-path fails) a fallback check on
 * the OTHER player (1 - a) via Ov002_CountActiveCardsOf.
 */
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern char gOv002_HandCounts[];

int Ov002_IsLockedByYataGarasu(int a) {
    int other;

    if (Ov002_SlotHasEffect(a, PLAYER_EFFECTS, 0x14ff) == 0)
        return 0;
    if (*(int *)(gOv002_HandCounts + (a & 1) * 0x868) != 0)
        return 0;
    if (Ov002_CountMonsters(a) != 0)
        return 0;
    if (Ov002_CountSpellsAndTraps(a) != 0)
        return 0;

    other = 1 - a;
    if (Ov002_CountInHand(other, 0x14ff) != 0)
        goto success;
    if (Ov002_CountActiveCardsOf(other, 0x14ff, -1) == 0)
        return 0;
success:
    return 1;
}
