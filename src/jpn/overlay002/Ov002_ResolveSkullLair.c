#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);

int Ov002_ResolveSkullLair(Ov002Effect *effect) {
    int copy;
    Ov002CardWord *source;
    if (effect->effectNegated) return 0;
    copy = effect->copy;
    source = &DUEL.players[effect->player & 1].slots[effect->slot].card;
    if (copy != source->index * 2 + source->player) return 0;
    if (effect->targets[0] == 0) return 0;
    switch (EFFECTS.resolveResult) {
    case 0x80:
        if (Ov002_CountFittingSlots(effect) == 0) return 0;
        if (gOv002_PlayerTypes[effect->player] == 1) {
            int j;
            int i;
            for (i = 0; i < 2; i++) {
                int player = effect->player ^ (i == 0 ? 1 : 0);

                for (j = 0; j <= 4; j++) {
                    if (Ov002_EffectStillFitsSlot(effect, player, j)) {
                        Ov002_DestroySlot(effect, player, j);
                        return 0;
                    }
                }
            }
            return 0;
        }
        Ov002_ShowPrompt(effect->player, MSG_DESTROY_MONSTER);
        Ov002_StartSlotSelection(effect->player, effect->id, (int)Ov002_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) return 0x80;
        Ov002_DestroySlot(effect, DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex);
        return 0;
    default: return 0;
    }
}
