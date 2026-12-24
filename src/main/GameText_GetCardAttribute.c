/* GameText_GetCardAttribute: similar to GameText_GetCardType with offset 0x212.
 * (split as +0x12 + +0x200 because 0x212 doesn't fit in 8-bit
 * rotated immediate.)
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldreq r0, .L_0202c248
 *     ldmeqia sp!, {r3, pc}
 *     add   r0, r0, #0x12
 *     add   r0, r0, #0x200
 *     bl    GameText_Get
 *     ldmia sp!, {r3, pc}
 *  .L_0202c248: .word data_020c6a9c
 */

extern char data_020c6a9c[];
extern char *GameText_Get(int id);

char *GameText_GetCardAttribute(int id) {
    if (id == 0) return data_020c6a9c;
    return GameText_Get(id + 0x212);
}
