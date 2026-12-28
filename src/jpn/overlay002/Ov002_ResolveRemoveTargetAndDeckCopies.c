#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Card_GetFlipKind(int id);
extern int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags);
extern void Ov002_QueueRemoveFromPlayByDeckId(int player, int cardId, int all, int opposing);
extern void Ov002_QueueDeckShuffle(int player);
extern void Ov002_QueueWait(int threshold);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestShowOtherDeck(int player);

int Ov002_ResolveRemoveTargetAndDeckCopies(Ov002Effect *effect) {
    int packed;
    int side, slot, id;

    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, &packed) == 0) {
            return 0;
        }
        side = (u8)packed;
        slot = (u8)((u16)packed >> 8);
        if (Ov002_EffectStillFitsSlot(effect, side, slot) == 0) {
            return 0;
        }
        if (Ov002_CanEffectDestroySlot(effect, side, slot, 1) == 0) {
            return 0;
        }
        effect->targets[1] = Ov002_GetSlotCardId(side, slot);
        id = effect->targets[1];
        if (Ov002_RemoveSlotFromPlay(effect, side, slot, 2) == 0) {
            return 0;
        }
        Ov002_QueueWait(30);
        switch (effect->id) {
        case NOBLEMAN_OF_CROSSOUT:
            if (Card_IsMonster(id) != 0) {
                if (Card_GetFlipKind(id) == 1) {
                    return 0x7f;
                }
            }
            return 0;
        case NOBLEMAN_OF_EXTERMINATION:
            if (Card_GetType(id) == CARD_TYPE_TRAP) {
                return 0x7f;
            }
            return 0;
        }
        return 0;
    case 0x7f:
        Ov002_QueueRemoveFromPlayByDeckId(effect->player, effect->targets[1], 1, 0);
        return 0x7e;
    case 0x7e:
        Ov002_QueueRemoveFromPlayByDeckId(1 - effect->player, effect->targets[1], 1, 1);
        return 0x7d;
    case 0x7d:
        Ov002_RequestShowOtherDeck(effect->player);
        return 0x7c;
    case 0x7c:
        Ov002_RequestShowOtherDeck(1 - effect->player);
        return 0x7b;
    case 0x7b:
        Ov002_QueueDeckShuffle(effect->player);
        return 0x7a;
    case 0x7a:
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 1;
    }
    return 0;
}
