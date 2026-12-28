#include "../game/ov002_effect_steps.h"

extern s32 Ov002_FindInRemoved(u32 player, u32 copy);
extern int Ov002_QueueMoveCopyRemovedToHandOrExtra(Ov002Effect *effect, u32 player,
        Ov002CardWord *card);

/* Handles one target per call, the last one first: returns the card if it is still among the
 * removed ones, else does nothing for it. */
int Ov002_ResolveRecoverRemovedTargets(Ov002Effect *effect) {
    if (effect->choiceCount) {
        int copy = Ov002_GetTargetCopy(effect, effect->choiceCount - 1);
        int index = Ov002_FindInRemoved(effect->player, copy);
        if (index >= 0) {
            Ov002_QueueMoveCopyRemovedToHandOrExtra(effect, effect->player,
                    (Ov002CardWord *)(((char *)&DUEL) +
                            (effect->player & 1) * (int)sizeof(Ov002Player) + 0x5d0 + index * 4));
        }
        effect->choiceCount = (u16)(effect->choiceCount + 0xffff);
        return 0x80;
    }
    return 0;
}
