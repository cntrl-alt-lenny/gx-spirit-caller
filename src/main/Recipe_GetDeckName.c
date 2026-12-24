/* Recipe_GetDeckName: u16-table lookup + tail-call. Sibling of Recipe_GetDeckFile
 * with a different callee target (Deck_GetName vs Deck_GetFile).
 *
 *     ldr  r1, .L_02011b7c    ; data_020b4a2c
 *     mov  r0, r0, lsl #0x1
 *     ldr  ip, .L_02011b80    ; Deck_GetName
 *     ldrh r0, [r1, r0]
 *     bx   ip
 */

extern char *Deck_GetName(int i);
extern unsigned short data_020b4a2c[];

char *Recipe_GetDeckName(int i) {
    return Deck_GetName(data_020b4a2c[i]);
}
