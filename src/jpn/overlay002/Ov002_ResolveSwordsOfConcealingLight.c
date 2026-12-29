#include "../game/ov002_turn_view.h"
#include "ov002_core.h"

/* Scan both fields in one event group, starting with the turn player.
 * Ov002_EndEventGroup closes the group after both scans. */
int Ov002_ResolveSwordsOfConcealingLight(struct Ov002Effect *self) {
    int i;

    Ov002_BeginEventGroup();

    for (i = 0; i < 2; i++) {
        int xorval = data_ov002_022d008c.turnPlayer ^ i;
        int j;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(self, xorval, j) != 0) {
                Ov002_TrySetFaceDownDefence(self, xorval, j);
            }
        }
    }

    Ov002_EndEventGroup();
    return 0;
}
