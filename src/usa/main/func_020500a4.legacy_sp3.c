/* func_020500a4: 2x helper-returns-ptr + 2 strb writes (mwcc 1.2/sp4).
 *
 *     stmfd sp!, {lr}
 *     sub   sp, sp, #4
 *     bl    helper
 *     mov   r1, #0xff
 *     strb  r1, [r0, #964]
 *     bl    helper
 *     mov   r1, #0
 *     strb  r1, [r0, #965]
 *     add   sp, sp, #4
 *     ldmfd sp!, {pc}
 *
 * Sibling of func_02049ec4 but with no register saves needed (no args, byte writes only).
 */
#include "../game/match_record.h"

void func_020500a4(void) {
    DwcMatch_GetWork()->unk3c4 = 0xff;
    DwcMatch_GetWork()->unk3c5 = 0;
}
