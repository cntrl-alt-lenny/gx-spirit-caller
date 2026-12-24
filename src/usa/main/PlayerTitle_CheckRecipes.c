/* PlayerTitle_CheckRecipes: guarded double-counted scan.
 *   if (PlayerTitle_IsUnlocked(9) != 0) return;
 *   for (i = 0; i < 0x20; i++) {
 *       if (i == 0x16 || i == 0x17) continue;
 *       if (Recipe_IsAvailable(1, i) == 0) return;
 *   }
 *   PlayerTitle_Unlock(9);
 * (r4 = constant 1 first arg, hoisted out of loop.)
 */

extern int PlayerTitle_IsUnlocked(int x);
extern int Recipe_IsAvailable(int a, int b);
extern void PlayerTitle_Unlock(int x);

void PlayerTitle_CheckRecipes(void) {
    int i;
    if (PlayerTitle_IsUnlocked(9) != 0) {
        return;
    }
    for (i = 0; i < 0x20; i++) {
        if (i == 0x16 || i == 0x17) {
            continue;
        }
        if (Recipe_IsAvailable(1, i) == 0) {
            return;
        }
    }
    PlayerTitle_Unlock(9);
}
