/* CardText_GetState: returns the address of gCardText (a global
 * handle/pointer).
 *
 *     ldr r0, .L_0202c944
 *     bx  lr
 *   .L_0202c944: .word gCardText
 */

extern char gCardText[];

char *CardText_GetState(void) {
    return gCardText;
}
