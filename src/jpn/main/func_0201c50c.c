/* func_0201c50c: guarded double-counted scan.
 *   if (func_02009788(9) != 0) return;
 *   for (i = 0; i < 0x20; i++) {
 *       if (i == 0x16 || i == 0x17) continue;
 *       if (func_02008d00(1, i) == 0) return;
 *   }
 *   PlayerTitle_Unlock(9);
 * (r4 = constant 1 first arg, hoisted out of loop.)
 */

extern int func_02009788(int x);
extern int func_02008d00(int a, int b);
extern void PlayerTitle_Unlock(int x);

void func_0201c50c(void) {
    int i;
    if (func_02009788(9) != 0) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        if (i == 0x16 || i == 0x17) {
            continue;
        }
        if (func_02008d00(1, i) == 0) {
            return;
        }
    }
    PlayerTitle_Unlock(9);
}
