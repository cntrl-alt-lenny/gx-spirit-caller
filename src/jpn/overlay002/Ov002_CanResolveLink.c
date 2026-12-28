#include "../game/ov002_effect_steps.h"

enum { SKILL_DRAIN = 0x166c };

extern u32 Card_GetIcon(int id);
extern int Ov002_HasResolveEffectHandler(Ov002Effect *effect);

/* An effect can pass the negation check and still need the same copy in its source slot. */
int Ov002_CanResolveLink(Ov002Effect *card) {
    int icon;

    if (card->activationNegated) {
        return 0;
    }
    if (card->unk5) {
        return 1;
    }
    if (!Ov002_HasResolveEffectHandler(card)) {
        return 0;
    }
    if (card->effectNegated) {
        icon = Card_GetIcon(card->id);
        switch (icon) {
        case 2:
        case 3:
            if (card->category != 0 && card->id != SPARK_BLASTER) {
                return 0;
            }
            break;
        default:
            switch (card->id) {
            case COCOON_OF_EVOLUTION:
            case SPELLBINDING_CIRCLE:
            case KUNAI_WITH_CHAIN:
            case METALMORPH:
            case SHADOW_SPELL:
            case SOUL_EXCHANGE:
            case MASK_OF_DISPEL:
            case 0x1432:
            case NIGHTMARE_WHEEL:
            case BLAST_WITH_CHAIN:
            case SKILL_DRAIN:
            case BATTLE_SCARRED:
            case 0x173f:
            case INFERNO_FIRE_BLAST:
            case SHATTERED_AXE:
            case RARE_METALMORPH:
            case IMPENETRABLE_FORMATION:
                if (card->category != 0) {
                    return 0;
                }
                break;
            default:
                return 0;
            }
        }
    }
    icon = Card_GetIcon(card->id);
    switch (icon) {
    case 2:
    case 3:
    case 4:
        switch (card->id) {
        case MAGICAL_LABYRINTH:
        case CATHEDRAL_OF_NOBLES:
        case SMOKE_GRENADE_OF_THE_THIEF:
        case WAVE_MOTION_CANNON:
        case THE_FIRST_SARCOPHAGUS:
        case 0x19d8:
            break;
        default:
            if (card->category != OFF_FIELD_TRIGGER) {
                if (card->copy != COPY(SLOT(card->player, card->slot).card)) {
                    return 0;
                }
            }
            break;
        }
    }
    return 1;
}
