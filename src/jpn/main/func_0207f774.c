/* func_0207f774: 3-element fill of -1 starting at +0x8 (p[2..4]).
 * Rolled loop, leaf. */

void func_0207f774(int *p) {
    int i;
    for (i = 0; i < 3; i++)
        p[i + 2] = -1;
}
