#include "game/ov002_areas.h"
#include "ov002_core.h"

extern int Card_GetType(int id);
extern int func_ov002_021ca3f0(int player, int id);
extern int Ov002_CanFuseFromHandOrField(int player, int id);

/* Ov002_ListCardsForPowerBond: scan player's 0x3a0 id-array (bounded by the
 * data_ov002_022cf184 count); for each entry whose Card_GetType kind == 7
 * and passes the func_ov002_021ca3f0 / Ov002_CanFuseFromHandOrField gates, fire
 * Ov002_AddToCardList(player, 12, i). */
void Ov002_ListCardsForPowerBond(int player, int unused1, int unused2) {
    unsigned int count =
        *(unsigned int *)((char *)data_ov002_022cf184 + (player & 1) * 0x868);
    unsigned int i = 0;
    if (i < count) {
        struct Ov002Slot *arr = (struct Ov002Slot *)((char *)data_ov002_022cf16c +
                                                       (player & 1) * 0x868 + 0x3a0);
        do {
            int id = arr[i].id;
            if (Card_GetType(id) == 7) {
                if (func_ov002_021ca3f0(player, id) != 0) {
                    if (Ov002_CanFuseFromHandOrField(player, id) != 0) {
                        Ov002_AddToCardList(player, EXTRA_DECK, i);
                    }
                }
            }
            i++;
        } while (i < *(unsigned int *)(data_ov002_022cf16c + (player & 1) * 0x868 + 0x18));
    }
}
