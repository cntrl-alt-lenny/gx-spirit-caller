#include "../game/ov002_duel.h"

struct SA0 {
    u16 pad0;
    u16 bit0 : 1;
    u16 f1_5 : 5;
    u16 f6_11 : 6;
    u16 rest : 4;
    u16 pad4 : 6;
    u16 f6_14 : 9;
    u16 rest2 : 1;
};

extern int func_ov002_021b9d20(int a, int b);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateSendSelfToLevelUp(struct SA0 *a, int b);

int Ov002_CanActivateSilentMagicianLV4(struct SA0 *a, int b) {
    Ov002Slot *e = data_ov002_022cf08c.players[a->bit0 & 1].slots;
    if (a->f6_14 != e[a->f1_5].card.index * 2 + e[a->f1_5].card.player) {
        return 0;
    }
    if (a->f6_11 == 0x19) {
        return func_ov002_021b9d20(a->bit0, a->f1_5) < 5;
    }
    if (Ov002_SlotHasCurrentTurnEffect(a->bit0, a->f1_5, 0x181a) == 0) {
        return 0;
    }
    if (func_ov002_021b9d20(a->bit0, a->f1_5) < 5) {
        return 0;
    }
    return Ov002_CanActivateSendSelfToLevelUp((struct SA0 *)a, b);
}
