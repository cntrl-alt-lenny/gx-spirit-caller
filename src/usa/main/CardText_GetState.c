/* CardText_GetState: returns the address of gCardText (a global
 * handle/pointer).
 */

extern char gCardText[];

char *CardText_GetState(void) {
    return gCardText;
}
