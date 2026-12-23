/* func_ov002_0225974c: clear selectionKind and selectedAction
 * of data_ov002_022cf08c (the pool holds data_ov002_022d008c, 0x1000 further on).
 */
#include "../game/ov002_duel.h"

void func_ov002_0225974c(void) {
    data_ov002_022cf08c.selectionKind = 0;
    data_ov002_022cf08c.selectedAction = 0;
}
