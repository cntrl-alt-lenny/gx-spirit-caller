#include "../game/ov002_effect_steps.h"

extern int Ov002_FindExtremeMonsterStat(Ov002Effect *p, unsigned short *out);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

/* Destroys the monster that stands out by the card's stat. On a tie Bottomless Shifting Sand
 * destroys every fitting monster and other cards let the player pick one. */
int Ov002_ResolveDestroyByExtremeStat(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        effect->statStored = 0;
        effect->targets[0] = Ov002_FindExtremeMonsterStat(effect, 0);
        if (effect->targets[0] == 0xffff) {
            return 0;
        }
        effect->statStored = 1;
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
        int slot = DUEL.selectedArea + DUEL.selectedIndex;
        int player = DUEL.selectedPlayer;
        EFFECTS.targetIndex = 1 << (slot + (player << 4));
        return 0x78;
    }
    case 0x78:
        Ov002_DestroySlots(effect, EFFECTS.targetIndex);
        return 0;
    default:
        return 0;
    }
}
