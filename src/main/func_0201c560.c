/* func_0201c560: guarded double-counted scan.
 *   if (func_020097a4(9) != 0) return;
 *   for (i = 0; i < 0x20; i++) {
 *       if (i == 0x16 || i == 0x17) continue;
 *       if (func_02008d1c(1, i) == 0) return;
 *   }
 *   PlayerTitle_Unlock(9);
 * (r4 = constant 1 first arg, hoisted out of loop.)
 */

extern int func_020097a4(int x);
extern int func_02008d1c(int a, int b);
extern void PlayerTitle_Unlock(int x);

void func_0201c560(void) {
    int i;
    if (func_020097a4(9) != 0) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        if (i == 0x16 || i == 0x17) {
            continue;
        }
        if (func_02008d1c(1, i) == 0) {
            return;
        }
    }
    PlayerTitle_Unlock(9);
}
