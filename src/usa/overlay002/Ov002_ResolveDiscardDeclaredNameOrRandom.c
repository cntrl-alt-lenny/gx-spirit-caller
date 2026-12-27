#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_CountInHand(int, int);
extern void Ov002_DiscardHandCard(int, int, int);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_RunCanActivateTest(void *effect, int context);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov002_ResolveDiscardDeclaredNameOrRandom(Ov002Effect *effect, int previous) {
    u32 i;
    int id = effect->targets[0];

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        Ov002_QueueSetHandOpen(1 - effect->player, 1);
        if (Ov002_CountInHand(1 - effect->player, (u16)id) == 0) {
            return 0x78;
        }
        Ov002_ShowPrompt(effect->player, MSG_VIEW_HAND);
        return 0x7f;
    case 0x7f:
        func_ov002_021e2a4c();
        i = 0;
        if (i < DUEL.players[(1 - effect->player) & 1].handCount) {
            do {
                if (Card_HasSameName(DUEL.players[(1 - effect->player) & 1].hand[i].id, id) != 0) {
                    Ov002_DiscardHandCard((1 - effect->player), i, 1);
                }
                i++;
            } while (i < DUEL.players[(1 - effect->player) & 1].handCount);
        }
        func_ov002_021e2b6c();
        return 0x64;
    case 0x78:
        Ov002_ShowPrompt(effect->player, MSG_NO_HAND_TARGET);
        return 0x77;
    case 0x77:
        if (effect->id == MIND_CRUSH) {
            Ov002_RequestRandomDiscard(effect->player, 0, 1);
        }
        return 0x64;
    case 0x64:
        Ov002_QueueSetHandOpen(1 - effect->player, 0);
        return 0;
    }
    return 0;
}
