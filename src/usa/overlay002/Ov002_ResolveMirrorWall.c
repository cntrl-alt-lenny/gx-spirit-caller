#include "../game/ov002_effect_steps.h"
#include "../game/ov002_effects.h"

extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);

/* Links the attacker to this card, once, while the card is still in its slot. */
int Ov002_ResolveMirrorWall(Ov002Effect *effect) {
    int attacker = BATTLE.player;
    int attackerSlot = BATTLE.slot;
    Ov002CardWord *card;

    if (effect->effectNegated) {
        return 0;
    }
    card = &SLOT(effect->player, effect->slot).card;
    if (effect->copy != card->player + (card->index << 1)) {
        return 0;
    }
    /* EVENT_ATTACK, EVENT_REPLY or EVENT_BEFORE_CALCULATION */
    if ((u16)(effect->event + (0x10000 - EVENT_ATTACK)) <= 2 && attacker != effect->player &&
            !Ov002_GetSlotLinkKind(attacker, attackerSlot, effect->player, effect->slot)) {
        Ov002_TryAddSlotEffect(effect, attacker, attackerSlot,
                (u16)((u8)effect->player | ((u8)effect->slot << 8)), 7, 0);
    }
    return 0;
}
