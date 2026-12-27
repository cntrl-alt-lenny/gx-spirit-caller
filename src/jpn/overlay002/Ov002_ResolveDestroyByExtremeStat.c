#include "../game/ov002_effect_steps.h"

extern int Ov002_FindExtremeMonsterStat(unsigned short *, unsigned short *out);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlots(int, int);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);

int Ov002_ResolveDestroyByExtremeStat(Ov002Effect *effect, int unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        effect->unk7 = 0;
        effect->targets[0] = Ov002_FindExtremeMonsterStat((u16 *)effect, 0);
        if (effect->targets[0] == 0xffff) {
            return 0;
        }
        effect->unk7 = 1;
        return 0x7f;
    case 0x7f:
        if (Ov002_CountFittingSlots(effect) > 1) {
            switch (effect->id) {
            case BOTTOMLESS_SHIFTING_SAND:
                EFFECTS.targetIndex = Ov002_GetFittingSlots(effect);
                return 0x78;
            case HAMMER_SHOT:
            case CHTHONIAN_BLAST:
                Ov002_ShowPrompt(effect->player, MSG_DESTROY_MONSTER);
                break;
            default:
                Ov002_ShowPrompt(effect->player, MSG_DESTROY_OPPOSING_MONSTER);
                break;
            }
            Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectStillFitsSlot);
            return 0x7e;
        }
        EFFECTS.targetIndex = Ov002_GetFittingSlots(effect);
        return 0x78;
    case 0x7e: {
        if (Ov002_IsTargetPicked() == 0) {
            return 0x7f;
        }
        int sum = DUEL.selectedArea + DUEL.selectedIndex;
        int side = DUEL.selectedPlayer;
        EFFECTS.targetIndex = 1 << (sum + (side << 4));
        return 0x78;
    }
    case 0x78:
        Ov002_DestroySlots((int)effect, EFFECTS.targetIndex);
        return 0;
    default:
        return 0;
    }
}
