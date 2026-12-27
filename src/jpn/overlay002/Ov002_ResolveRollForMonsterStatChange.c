#include "../game/ov002_effect_steps.h"

extern char data_ov002_022d0d8c[];
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int func_ov002_021d5918(Ov002Effect *, int j, int i, unsigned short, unsigned short two,
        unsigned short);
extern void Ov002_RequestDieRoll(int player, int slot);

int Ov002_ResolveRollForMonsterStatChange(Ov002Effect *effect) {
    int i;
    int j;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 5; i++) {
                if (Ov002_EffectStillFitsSlot((int)effect, j, i) != 0) {
                    func_ov002_021d5918(effect, j, i, effect->id, 2,
                            (unsigned short)(*(unsigned short *)(data_ov002_022d0d8c + 0xb0) *
                            100));
                }
            }
        }
        return 0;
    }
    return 0;
}
