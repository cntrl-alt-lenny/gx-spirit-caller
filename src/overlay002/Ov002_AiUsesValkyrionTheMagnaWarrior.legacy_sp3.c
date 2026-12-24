/* Ov002_CanStillEnterBattlePhase must succeed and Ov002_CountMonsters
 * must find no monsters on the other side. */

typedef unsigned short u16;

struct FuncOv00202295b08Self { u16 f0; u16 b0 : 1; };

extern int Ov002_CountMonsters(int v);
extern int Ov002_CanStillEnterBattlePhase(int b0);

int Ov002_AiUsesValkyrionTheMagnaWarrior(struct FuncOv00202295b08Self *self) {
    if (Ov002_CanStillEnterBattlePhase(self->b0) != 0) {
        if (Ov002_CountMonsters(1 - self->b0) == 0) return 1;
    }
    return 0;
}
