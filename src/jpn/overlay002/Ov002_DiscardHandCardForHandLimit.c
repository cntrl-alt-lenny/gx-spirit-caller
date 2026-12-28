#include "../game/ov002_duel.h"
/* Ov002_DiscardHandCardForHandLimit: for arg1 >= 0, post via Ov002_QueueHandCardDeparture with the
 * Ov002_GetCardWord
 * lookup (variant of 021d792c, flags 1,2). */
extern void *Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags, int kind, int active,
        int mode);

void Ov002_DiscardHandCardForHandLimit(int arg0, int arg1) {
    if (arg1 < 0)
        return;
    Ov002_QueueHandCardDeparture(arg0, Ov002_GetCardWord(arg0, 0xB, arg1), 0, 0xE, 1, 2);
}
