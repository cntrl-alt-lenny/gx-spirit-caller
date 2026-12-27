#include "../game/ov002_effect_steps.h"

extern int Ov002_GoesToGraveByOwnerAndKind(int bit0, int k);
extern int Ov002_FindCard(unsigned int copy);
extern void Ov002_QueueMoveCopyRemovedToGrave(int lowByte, int defResult);

int Ov002_ResolveReturnRemovedTargetsToGrave(Ov002Effect *effect) {
    int defResult;
    int callResult;
    int highByte;

    if (Ov002_GoesToGraveByOwnerAndKind(effect->player, 1) == 0) {
        return 0;
    }
    if (effect->unk7 == 0) {
        goto return_zero;
    }
    defResult = Ov002_GetTargetCopy(effect, effect->unk7 - 1);
    callResult = Ov002_FindCard(defResult);
    highByte = ((u16)callResult >> 8) & 0xff;
    if (highByte == 15) {
        Ov002_QueueMoveCopyRemovedToGrave(callResult & 0xff, defResult);
    }
    effect->unk7--;
    return 0x80;
return_zero:
    return 0;
}
