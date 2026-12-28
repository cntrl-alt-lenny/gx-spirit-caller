/* Story_GetDuelEffectVariant: tick GetSystemWork + Story_GetPart; range-map Story_GetChapter()'s
 * result to {>=23:2, >=21:1, else 0}. */
struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern int Story_GetChapter(void);
extern int Story_GetPart(void);

int Story_GetDuelEffectVariant(void) {
    int v;

    GetSystemWork();
    v = Story_GetChapter();
    Story_GetPart();
    if (v >= 23) {
        return 2;
    }
    if (v >= 21) {
        return 1;
    }
    return 0;
}
