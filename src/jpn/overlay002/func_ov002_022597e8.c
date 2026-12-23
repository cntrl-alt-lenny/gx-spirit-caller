/* func_ov002_022597e8: clear `selectionKind`, then store `arg + 0xd` to `selectedAction`. */
#include "../game/ov002_duel.h"

void func_ov002_022597e8(int arg) {
    data_ov002_022cf08c.selectionKind = 0;
    data_ov002_022cf08c.selectedAction = arg + 0xd;
}
