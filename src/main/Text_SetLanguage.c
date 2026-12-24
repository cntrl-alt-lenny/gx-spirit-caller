/* Text_SetLanguage: store 1 to `*gTextSettings` if arg > 0, else store 0.
 *
 *     cmp r0, #0x0
 *     movgt r1, #0x1
 *     ldr r0, .L_02001d80
 *     movle r1, #0x0
 *     str r1, [r0, #0x0]
 *     bx  lr
 */

extern int gTextSettings;

void Text_SetLanguage(int arg) {
    gTextSettings = (arg > 0) ? 1 : 0;
}
