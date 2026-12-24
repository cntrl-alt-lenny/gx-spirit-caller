/* Card_GetAttribute reads bits 7 to 4 of the second card data word.
 * The cast keeps the signed comparison used in the original. */
extern unsigned int Card_GetAttribute(int x);

int Card_IsMonster(int x) {
    if (x == 0) goto zero;
    if ((int)Card_GetAttribute(x) < 8) return 1;
zero:
    return 0;
}
