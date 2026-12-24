typedef unsigned short u16;
struct Self { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern int Ov002_CountMonsters(int x);
extern int func_ov002_0227d9a8(int x);

int Ov002_AiRepliesWithGiftOfTheMysticalElf(struct Self *self) {
    int n = Ov002_CountMonsters(1 - self->b0);
    n = n + Ov002_CountMonsters(self->b0);
    if (n <= 2) return 0;
    return func_ov002_0227d9a8(self->b0);
}
