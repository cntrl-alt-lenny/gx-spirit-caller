/* func_0204b0c0: linear scan over a global table's parallel arrays.
 *
 *     stmdb sp!, {r4, r5, lr}; sub sp, sp, #0x4
 *     cmp r1, #0x0; moveq r4, #0x1; mov r5, r0; movne r4, #0x0
 *     bl func_0204987c
 *     ldrb r0, [r0, #0xd]
 *     cmp r4, r0
 *     bgt .L_c8
 *   .L_8c:
 *     bl func_0204987c
 *     add r0, r0, r4, lsl #0x2; ldr r0, [r0, #0xf4]
 *     cmp r5, r0
 *     bne .L_b4
 *     bl func_0204987c
 *     add r0, r0, r4
 *     ldrb r0, [r0, #0x2c8]
 *     ldmia sp!, {r4, r5, pc}
 *   .L_b4:
 *     add r4, r4, #0x1
 *     bl func_0204987c
 *     ldrb r0, [r0, #0xd]
 *     cmp r4, r0
 *     ble .L_8c
 *   .L_c8:
 *     mov r0, #0xff
 *     ldmia sp!, {r4, r5, pc}
 *
 * func_0204987c() is a no-arg singleton accessor re-invoked at every use
 * (mwcc never caches the pointer across calls), returning a struct with a
 * byte count at 0xd, a 4-byte-stride array at 0xf4, and a byte array at
 * 0x2c8. Classic mwcc loop rotation: upfront guard test, do-while body.
 */
#include "../game/match_record.h"

int func_0204b0c0(int in, int flag) {
    int i;

    for (i = (flag == 0) ? 1 : 0; i <= func_0204987c()->count; i++) {
        if (in == func_0204987c()->unkf4[i]) {
            return func_0204987c()->unk2c8[i];
        }
    }
    return 0xff;
}
