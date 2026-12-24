/* Ov002_AiUsesCyberStein: gate on Ov002_CanStillEnterBattlePhase(b0); then require
 * Ov002_CountMonsters(!b0)<2; result is func_ov002_02281650(self,!b0,0)==0. */
struct SelfB0 {
    unsigned short _pad0;
    unsigned short b0 : 1;
};

extern int Ov002_CanStillEnterBattlePhase(int b0);
extern int Ov002_CountMonsters(int notB0);
extern int func_ov002_02281650(void *self, int notB0, int zero);

int Ov002_AiUsesCyberStein(void *self) {
    struct SelfB0 *s = (struct SelfB0 *)self;

    if (Ov002_CanStillEnterBattlePhase(s->b0) == 0)
        return 0;
    if (Ov002_CountMonsters(1 - s->b0) >= 2)
        return 0;

    return func_ov002_02281650(self, 1 - s->b0, 0) == 0;
}
