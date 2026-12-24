/* Keys_SetFastRepeat: write 2 bytes to global+0xb5e/0xb5f. */

extern char gSharedState[];
void Keys_SetFastRepeat(int a, int b) {
    gSharedState[0xb5e] = (char)a;
    gSharedState[0xb5f] = (char)b;
}
