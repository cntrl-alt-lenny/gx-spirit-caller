typedef unsigned short u16;
struct Self { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern char data_ov002_022d016c[];
extern int  Ov002_IsFieldSpell(int id);
extern int  func_ov002_022576d8(struct Self *self);
extern int  func_ov002_0228c864(int b0, int p, void *fn);
extern int  func_ov002_0228dda8(int arg0, int arg1);

int Ov002_AiRepliesWithBattleScarred(struct Self *self) {
    int p;
    if (*(int *)(data_ov002_022d016c + 0xcec) != self->b0) return 0;
    if (*(int *)(data_ov002_022d016c + 0xcf8) != 0) return 0;
    if (Ov002_IsFieldSpell(0x169f) != 0) return 0;
    p = func_ov002_022576d8(self);
    return func_ov002_0228c864(self->b0, p, (void *)func_ov002_0228dda8) >= 0;
}
