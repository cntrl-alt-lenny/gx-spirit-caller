/* Ov011_RequestMapScript: set the field at bits 23:21 of +0x2b0 to 1
 * (clear bits 28:21, then set bit 21).
 *
 *     ldr   r1, =gOv011_MapScene
 *     ldr   r0, =0xe01fffff
 *     ldr   r2, [r1, #0x2b0]
 *     and   r0, r2, r0
 *     orr   r0, r0, #0x200000
 *     str   r0, [r1, #0x2b0]
 *     bx    lr
 */

extern char gOv011_MapScene[];

void Ov011_RequestMapScript(void) {
    *(int *)(gOv011_MapScene + 0x2b0) =
        (*(int *)(gOv011_MapScene + 0x2b0) & 0xe01fffff) | 0x200000;
}
