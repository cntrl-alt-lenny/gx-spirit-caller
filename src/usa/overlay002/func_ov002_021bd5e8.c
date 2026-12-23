/* func_ov002_021bd5e8: event-code match — true if arg0 is the special 0x10f4
 * while fieldSpell is 0x150b, or simply if arg0 equals fieldSpell. */
#include "../game/ov002_duel.h"

int func_ov002_021bd5e8(int arg0) {
    if (arg0 == 0x10f4 && data_ov002_022cf08c.fieldSpell == 0x150b)
        return 1;
    return data_ov002_022cf08c.fieldSpell == arg0;
}
