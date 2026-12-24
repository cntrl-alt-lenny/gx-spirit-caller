typedef unsigned short u16;
struct Self { u16 f0; u16 b0:1; u16 rest:15; };
struct Card { unsigned int id:13; unsigned int owner:1; unsigned int rest:18; };
extern int func_ov002_022806a4(int a, int b, int c);
extern int *Ov002_GetChosenListCard(void);
extern void func_ov002_02280a1c(int player, int *a, int *b, int flag);
extern int Card_GetAttack(int unused0);
extern int Card_GetFrame(int unused0);
extern int Card_GetFlipKind(int id);
extern int func_ov002_0227d27c(int id);
int Ov002_AiUsesMonsterReborn(struct Self *self) {
    struct Card *p;
    int id;
    int a, b;
    int max;
    if (func_ov002_022806a4(self->b0, self->f0, 0) >= 0) {
        p = (struct Card *)Ov002_GetChosenListCard();
        id = p->id;
        func_ov002_02280a1c(1-self->b0, &a, &b, 0);
        if (Card_GetAttack(id) > 0x6a4 &&
            Card_GetAttack(id) > (a > b ? a : b) ||
            Card_GetFrame(id) != 0 && Card_GetFlipKind(id) == 0) {
            if (p->owner != self->b0) {
                if (func_ov002_0227d27c(id) != 0) return 0;
            }
            return 1;
        }
    }
    return 0;
}
