extern int Link_GetKind(void);
extern int func_020196a4(void);

/* EUR also returns 0 here when the word at 0xb88 of the main state is 3. */
int Duel_IsShadowDuel(void) {
    if (Link_GetKind()) return 0;
    return func_020196a4();
}
