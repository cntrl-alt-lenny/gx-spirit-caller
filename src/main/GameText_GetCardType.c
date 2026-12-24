/* GameText_GetCardType: null-guarded offset call. If arg == 0, return
 * &data_020c6a9c (predicated `ldreq + ldmeqia`). Else call
 * GameText_Get(arg + 0x1f4).
 *
 *     stmdb sp!, {r3, lr}
 *     cmp   r0, #0x0
 *     ldreq r0, .L_0202c224
 *     ldmeqia sp!, {r3, pc}
 *     add   r0, r0, #0x1f4
 *     bl    GameText_Get
 *     ldmia sp!, {r3, pc}
 *  .L_0202c224: .word data_020c6a9c
 */

extern char data_020c6a9c[];
extern char *GameText_Get(int id);

char *GameText_GetCardType(int id) {
    if (id == 0) return data_020c6a9c;
    return GameText_Get(id + 0x1f4);
}
