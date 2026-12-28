extern int Link_GetKind(void);
extern int Story_IsShadowDuel(void);

/* EUR also returns 0 here when the word at 0xb88 of the main state is 3. */
int Duel_IsShadowDuel(void) {
    if (Link_GetKind()) return 0;
    return Story_IsShadowDuel();
}
