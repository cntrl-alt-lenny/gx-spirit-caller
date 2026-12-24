typedef unsigned short u16;

struct S02296ac0 { u16 f0; u16 b0 : 1; u16 rest : 15; };

extern int Ov002_CanStillEnterBattlePhase(int bit);
extern int func_ov002_02280870(unsigned int bit);
extern int Ov002_CountMonstersByPosition(unsigned int bit, unsigned int k);

int Ov002_AiUsesHHeatedHeart(struct S02296ac0 *self) {
    if (Ov002_CanStillEnterBattlePhase(self->b0) == 0) return 0;
    if (func_ov002_02280870(self->b0) <= 0) return 0;
    return Ov002_CountMonstersByPosition(1 - self->b0, 1) != 0;
}
