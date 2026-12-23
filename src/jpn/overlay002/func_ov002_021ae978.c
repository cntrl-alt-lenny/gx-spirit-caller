/* func_ov002_021ae978: helper + 2 stores at pool-loaded global.
 *
 *     push  {r3, lr}
 *     bl    helper
 *     ldr   r1, [pc, #16]        ; r1 = pool addr (&data_ov002_022d008c,
 *                                ; = data_ov002_022cf08c + 0x1000)
 *     mov   r0, #0
 *     str   r0, [r1, #0xcf4]
 *     mov   r0, #1
 *     str   r0, [r1, #0xd04]
 *     pop   {r3, pc}
 *
 * The trick: function returns `1` — the last `mov r0, #1` does double- duty as the field-write AND the
 * return value, so mwcc must allocate r1 (not r0) for the pool pointer.
 */
#include "../game/ov002_duel.h"

extern void func_ov002_021ae7bc(void);

int func_ov002_021ae978(void) {
    func_ov002_021ae7bc();
    data_ov002_022cf08c.timeUpTurn = 0;
    data_ov002_022cf08c.duelKind = 1;
    return 1;
}
