/* Keep the scale and offset before dividing by 40 to match the original. */
extern char *GetSystemWork(void);
extern int Duelist_ChooseDeck(int a, int b);
extern int Deck_GetLevel(int);

int Duelist_GetStars(int p) {
    int n;
    GetSystemWork();
    n = Deck_GetLevel(Duelist_ChooseDeck(p, 0));
    return (n * 4 + 20) / 40 + 1;
}
