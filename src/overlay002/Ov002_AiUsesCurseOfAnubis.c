struct Ov0293a5cSelf {
    char _pad0[2];
    unsigned short b0 : 1;
};

extern int Ov002_CanStillEnterBattlePhase(int bit);
extern int func_ov002_021be384(int bit, int i, int one);

int Ov002_AiUsesCurseOfAnubis(struct Ov0293a5cSelf *self) {
    int i;
    int accum;
    int result;

    accum = 0;
    result = Ov002_CanStillEnterBattlePhase(self->b0);
    if (result == 0)
        return accum;
    for (i = 0; i <= 4; i++) {
        accum += func_ov002_021be384(self->b0, i, 1);
    }
    return (accum >= 2) ? 1 : 0;
}
