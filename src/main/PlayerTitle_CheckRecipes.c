/* The title requires every built-in recipe except numbers 23 and 24. */
extern int PlayerTitle_IsUnlocked(int title);
extern int Recipe_IsAvailable(int group, int index);
extern void PlayerTitle_Unlock(int title);

void PlayerTitle_CheckRecipes(void) {
    int index;

    if (PlayerTitle_IsUnlocked(9) != 0) {
        return;
    }
    for (index = 0; index < 32; index++) {
        if (index == 22 || index == 23) {
            continue;
        }
        if (Recipe_IsAvailable(1, index) == 0) {
            return;
        }
    }
    PlayerTitle_Unlock(9);
}
