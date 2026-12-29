/* Card_IsBackRowSettableMonster: x == 0x1A9F as a 0/1 result, branch form.
 *
 *     ldr r1,=0x1A9F; cmp r0,r1; bne .L; mov r0,#1; bx lr
 *  .L: mov r0,#0; bx lr
 */

#include "../game/card_tests.h"

int Card_IsBackRowSettableMonster(int x) {
    switch (x) {
    case 0x1A9F:
        return 1;
    }
    return 0;
}
