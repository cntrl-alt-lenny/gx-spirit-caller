/* func_ov006_021c9dc8: zero-fill 0x8c bytes of data_ov006_0225df48, return 1.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r1, =data_ov006_0225df48
 *     mov   r0, #0x0
 *     mov   r2, #0x8c
 *     bl    Fill32              ; memfill(value, dest, count)
 *     mov   r0, #0x1
 *     ldmia sp!, {r3, pc}
 */

#include <nitro/mi.h>

extern char data_ov006_0225df48[];

int func_ov006_021c9dc8(int unused0) {
    Fill32(0, data_ov006_0225df48, 0x8c);
    return 1;
}
