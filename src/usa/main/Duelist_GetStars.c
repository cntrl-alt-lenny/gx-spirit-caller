/* Duelist_GetStars (main, class D) — constant-divisor magic-divide (0x66666667 asr#4 = /40). MED tier,
 * expect iteration. Sequence: p=r0(->r4 across calls). GetSystemWork() (side effect, result
 * discarded). Duelist_ChooseDeck(p, 0) (side effect). n = Deck_GetLevel(). Then r0=n<<2; r1=r0+0x14;
 * result = (n*4+20)/40 + 1. The /40 is the 0x66666667 magic with asr#4 (proven /40). KEEP the pre-
 * scale literal: write (n*4 + 20)/40, NOT the algebraically-equal (n+5)/10, so mwcc emits
 * lsl#2;add#0x14 before the magic, matching the asm's r0<<2 / add r1,#0x14.
 */
extern char *GetSystemWork(void);
extern int Duelist_ChooseDeck(int a, int b);
extern int Deck_GetLevel(int);

int Duelist_GetStars(int p) {
    int n;
    GetSystemWork();
    n = Deck_GetLevel(Duelist_ChooseDeck(p, 0));
    return (n * 4 + 20) / 40 + 1;
}
