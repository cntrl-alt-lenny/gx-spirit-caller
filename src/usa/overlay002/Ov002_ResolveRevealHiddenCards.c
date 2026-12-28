#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueFlipCardDisplay(int player, int slot, int faceUp);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueWait(int threshold);
extern int Ov002_RejectRevealSelection(int player, int area, int index);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);

int Ov002_ResolveRevealHiddenCards(Ov002Effect *effect) {
    int special = 0;
    int j, i, player;

    if (effect->id == MIND_HAXORZ) {
        special = 1;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (special) {
            Ov002_QueueSetHandOpen(1 - effect->player, 1);
        }
        for (i = 0; i < 2; i++) {
            player = i ^ effect->player;
            for (j = 0; j <= 10; j++) {
                if (Ov002_EffectStillFitsSlot(effect, player, j)) {
                    Ov002_QueueFlipCardDisplay(player, j, 1);
                }
            }
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_QueueWait(30);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_RejectRevealSelection);
        }
        return 0x7f;
    case 0x7f:
        for (i = 0; i < 2; i++) {
            player = i ^ effect->player;
            for (j = 0; j <= 10; j++) {
                if (Ov002_EffectStillFitsSlot(effect, player, j)) {
                    Ov002_QueueFlipCardDisplay(player, j, 0);
                }
            }
        }
        if (special) {
            Ov002_QueueSetHandOpen(1 - effect->player, 0);
        }
        return 0;
    }
    return 0;
}
