/* Recipe_GetDeckFile: u16-table lookup + tail-call.
 *
 *     ldr  r1, .L_02011b60    ; data_020b4a2c
 *     mov  r0, r0, lsl #0x1
 *     ldr  ip, .L_02011b64    ; Deck_GetFile
 *     ldrh r0, [r1, r0]
 *     bx   ip
 */

extern unsigned short Deck_GetFile(unsigned short v);
extern unsigned short data_020b4a2c[];

unsigned short Recipe_GetDeckFile(int i) {
    return Deck_GetFile(data_020b4a2c[i]);
}
