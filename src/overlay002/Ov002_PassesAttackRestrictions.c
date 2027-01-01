#include "game/ov002_turn.h"
#include "game/card_ids.h"

#include "game/ov002_core.h"
#include "game/ov002_attack.h"
#include "game/ov002_counters.h"
#include "game/ov002_field_counts.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

#define LOCAL_PLAYER DUEL_INFO.localPlayer
#define ACTION_BLOCK_REASON TURN.actionBlockReason

/* Shown as the reason the card cannot attack. */
enum { MESSAGE_ATTACK_PROHIBITED = 0x10, MESSAGE_CANNOT_ATTACK = 0x13 };

#define SLOT_FLAGS SLOT(player, slot).flags
#define ANY_OF_BITS_16_TO_18 \
    (((SLOT_FLAGS >> 16) & 1) || ((SLOT_FLAGS >> 17) & 1) || ((SLOT_FLAGS >> 18) & 1))

/* Whether the monster may attack. With declaring set, the checks that come with
 * declaring an attack are made too, also whether its costs can be paid. Nothing is paid here. */
int Ov002_PassesAttackRestrictions(int player, int slot, int declaring) {
    int id, effectsOn, type, level, attack, spellImmunity, trapImmunity, opponent;
    int ownSpellImmune, otherSpellImmune, otherTrapImmune;
    Ov002CardStats stats;

    id = Ov002_GetSlotCardId(player, slot);
    effectsOn = !((SLOT_FLAGS >> 6) & 1);
    if ((SLOT_FLAGS >> 24) & 1) {
        goto cannotAttack;
    }
    if (Ov002_IsSlotProhibited(player, slot)) {
        if (player == LOCAL_PLAYER) {
            ACTION_BLOCK_REASON = MESSAGE_ATTACK_PROHIBITED;
        }
        return 0;
    }
    if (Ov002_CountActiveCardsOf(player, ULTIMATE_TYRANNO, -1)) {
        if (id != ULTIMATE_TYRANNO || SLOT(player, slot).counter == 0) {
            int i;
            for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                if (i != slot && Ov002_GetSlotCardId(player, i) == ULTIMATE_TYRANNO &&
                    SLOT(player, i).counter != 0) {
                    goto cannotAttack;
                }
            }
        }
    }
    Ov002_ComputeCardStats(player, slot, &stats);
    type = stats.kind;
    level = stats.level;
    attack = stats.attack;
    spellImmunity = Ov002_GetSpellImmunityMask(player, slot);
    trapImmunity = Ov002_GetTrapImmunityMask(player, slot);
    if (Ov002_CountEffectiveSlotLinksById(player, slot, EKIBYO_DRAKMORD)) {
        goto cannotAttack;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, MASK_OF_THE_ACCURSED)) {
        goto cannotAttack;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, FLINT)) {
        goto cannotAttack;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, SPELLBINDING_CIRCLE)) {
        goto cannotAttack;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, SHADOW_SPELL)) {
        goto cannotAttack;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, NIGHTMARE_WHEEL)) {
        goto cannotAttack;
    }
    otherTrapImmune = trapImmunity & 2;
    if (otherTrapImmune <= 0 &&
        Ov002_CountEnabledSpellTrapsCounterAtLeast(1 - player, WALL_OF_REVEALING_LIGHT, attack)) {
        goto cannotAttack;
    }
    ownSpellImmune = spellImmunity & 1;
    if (ownSpellImmune <= 0 &&
        Ov002_CountSpellTrapsBelowCounterLimit(player, NIGHTMARE_S_STEELCAGE)) {
        goto cannotAttack;
    }
    otherSpellImmune = spellImmunity & 2;
    if (otherSpellImmune <= 0 &&
        Ov002_CountSpellTrapsBelowCounterLimit(1 - player, NIGHTMARE_S_STEELCAGE)) {
        goto cannotAttack;
    }
    if (Ov002_CountActiveCardsExceptSides(VENGEFUL_BOG_SPIRIT, player, spellImmunity) &&
        ANY_OF_BITS_16_TO_18) {
        goto cannotAttack;
    }
    if (level >= 4 && Ov002_CountActiveCardsExceptSides(GRAVITY_BIND, player, trapImmunity)) {
        goto cannotAttack;
    }
    if (Ov002_CountActiveCards(THE_DARK_DOOR)) {
        int copy = Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, THE_DARK_DOOR);
        if (copy >= 0 && copy != COPY(SLOT(player, slot).card)) {
            goto cannotAttack;
        }
    }
    if (Ov002_CountEnabledSlotLinksById(player, slot, 0x1280)) {
        goto cannotAttack;
    }
    if (Ov002_CountEnabledSlotLinksById(player, slot, INVITATION_TO_A_DARK_SLEEP)) {
        goto cannotAttack;
    }
    if (Ov002_CountEnabledSlotLinksById(player, slot, THE_UNHAPPY_GIRL)) {
        goto cannotAttack;
    }
    if (Ov002_CountActiveCards(THOUSAND_EYES_RESTRICT) - (id == THOUSAND_EYES_RESTRICT) > 0) {
        goto cannotAttack;
    }
    opponent = 1 - player;
    if (Ov002_CountActiveCardsOf(opponent, 0x1865, -1) && ANY_OF_BITS_16_TO_18) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, LEVEL_MODULATION)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, 0x1208)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, TRIBUTE_DOLL)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, 0x156a)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, 0x1900)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, SILENT_FIEND)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, FAKE_HERO)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, RITUAL_FOREGONE)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, slot, INSTANT_FUSION)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffectValue(player, slot, MAGICIANS_UNITE, 0)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffectValue(player, slot, UNION_ATTACK, 1)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION) &&
        !Ov002_SlotHasEffect(player, slot, DIFFUSION_WAVE_MOTION)) {
        goto cannotAttack;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, FEATHER_SHOT)) {
        if (COPY(SLOT(player, slot).card) !=
            Ov002_GetSlotEffectValue(player, PLAYER_EFFECTS, FEATHER_SHOT)) {
            goto cannotAttack;
        }
    }
    if (Ov002_SlotHasEffectKind(player, PLAYER_EFFECTS, 0x1a02, 2)) {
        goto cannotAttack;
    }
    if (ownSpellImmune <= 0 && Ov002_SlotHasEffect(player, PLAYER_EFFECTS, MISFORTUNE)) {
        goto cannotAttack;
    }
    switch (id) {
    case BLUE_EYES_WHITE_DRAGON_0FA6:
    case BLUE_EYES_WHITE_DRAGON_0FA7:
        if (!Ov002_SlotHasEffect(player, slot, BURST_STREAM_OF_DESTRUCTION) &&
            Ov002_SlotHasEffect(player, PLAYER_EFFECTS, BURST_STREAM_OF_DESTRUCTION)) {
            goto cannotAttack;
        }
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x15e0) == 0) {
            break;
        }
        goto cannotAttack;
    case RED_EYES_B_DRAGON:
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, INFERNO_FIRE_BLAST) == 0) {
            break;
        }
        goto cannotAttack;
    case MANGA_RYU_RAN:
    case TOON_MERMAID:
    case TOON_SUMMONED_SKULL:
    case BLUE_EYES_TOON_DRAGON:
    case TOON_MASKED_SORCERER:
    case TOON_GEMINI_ELF:
    case TOON_CANNON_SOLDIER:
    case TOON_GOBLIN_ATTACK_FORCE:
        if (effectsOn && ANY_OF_BITS_16_TO_18) {
            goto cannotAttack;
        }
        break;
    case 0x1622:
        if (effectsOn) {
            if (Ov002_CountFieldCardsIncludingBattle(player) > 1) {
                goto cannotAttack;
            }
            if (DUEL.players[player & 1].handCount == 0) {
                break;
            }
            goto cannotAttack;
        }
        break;
    case METAL_REFLECT_SLIME:
    case METAL_FIEND_TOKEN:
        if (id == SLOT(player, slot).card.id) {
            goto cannotAttack;
        }
        break;
    case CHAOS_SORCERER:
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case 0x19c8:
        if (Ov002_SlotHasEffect(player, slot, TIME_WIZARD) == 0) {
            break;
        }
        goto cannotAttack;
    case 0x161b:
        if (effectsOn && ANY_OF_BITS_16_TO_18) {
            goto cannotAttack;
        }
        break;
    case 0x17c7:
    case 0x17c8:
        if (effectsOn && (((SLOT_FLAGS >> 16) & 1) || ((SLOT_FLAGS >> 18) & 1))) {
            goto cannotAttack;
        }
        break;
    }
    if (!Ov002_HasDirectAttackBlocker(opponent) &&
        !Ov002_PassesDirectAttackRestrictions(player, slot)) {
        goto cannotAttack;
    }
    if (declaring) {
        if (otherSpellImmune <= 0 &&
            Ov002_CountSpellTrapsBelowCounterLimit(opponent, SWORDS_OF_REVEALING_LIGHT)) {
            goto cannotAttack;
        }
        if (type != 7 && Ov002_CountEffectiveSlotLinksById(player, slot, PARALYZING_POTION)) {
            goto cannotAttack;
        }
        if (attack >= 1500 &&
            Ov002_CountActiveCardsExceptSides(MESSENGER_OF_PEACE, player, spellImmunity)) {
            goto cannotAttack;
        }
        if (type == 10 && otherSpellImmune <= 0 &&
            Ov002_CountActiveCardsOf(opponent, INSECT_BARRIER, -1)) {
            goto cannotAttack;
        }
        if (Ov002_SlotHasEffect(player, slot, MIND_CONTROL)) {
            goto cannotAttack;
        }
        if (Ov002_CountActiveCardsExceptSides(ARRAY_OF_REVEALING_LIGHT, player, spellImmunity) &&
            ANY_OF_BITS_16_TO_18) {
            if (type == SLOT(player, FIELD_SLOT).counter) {
                goto cannotAttack;
            }
            if (type == SLOT(opponent, FIELD_SLOT).counter) {
                goto cannotAttack;
            }
        }
        if ((trapImmunity & 1) <= 0 &&
            Ov002_CountEnabledCardsWithCounter(player, THE_REGULATION_OF_TRIBE, type)) {
            goto cannotAttack;
        }
        if (otherTrapImmune <= 0 &&
            Ov002_CountEnabledCardsWithCounter(opponent, THE_REGULATION_OF_TRIBE, type)) {
            goto cannotAttack;
        }
        if (otherTrapImmune <= 0 && Ov002_CountActiveCardsOf(opponent, ELEMENTAL_ABSORBER, -1)) {
            int i;
            for (i = 1; i <= 6; i++) {
                if ((stats.flags & (1 << i)) &&
                    Ov002_CountEnabledCardsWithCounter(opponent, ELEMENTAL_ABSORBER, i)) {
                    goto cannotAttack;
                }
            }
        }
        if (attack >= 1900 && Ov002_CountActiveCards(0x1523)) {
            goto cannotAttack;
        }
        if (Ov002_SlotHasEffect(player, slot, HARPIE_LADY_3)) {
            goto cannotAttack;
        }
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, THREATENING_ROAR)) {
            goto cannotAttack;
        }
        if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, 0x172d)) {
            goto cannotAttack;
        }
        switch (id) {
        case 0x1441:
            if (effectsOn == 0) {
                break;
            }
            goto cannotAttack;
        case 0x14db:
            if (!effectsOn) {
                break;
            }
            if (Ov002_CountFaceUpMonstersOfTypeExcept(player, 1, slot) != 0) {
                break;
            }
            goto cannotAttack;
        case 0x1813:
        case TRICKY_TOKEN:
        case PHANTASM_TOKEN:
            goto cannotAttack;
        case SUPER_CONDUCTOR_TYRANNO:
            if (Ov002_SlotHasEffect(player, slot, TIME_WIZARD) != 0) {
                goto cannotAttack;
            }
            break;
        }
    }
    if (declaring) {
        int cost = 0;
        if (effectsOn) {
            switch (id) {
            case DARK_ELF:
            case 0x18a4:
                cost = 1000;
                break;
            case MANGA_RYU_RAN:
            case TOON_MERMAID:
            case TOON_SUMMONED_SKULL:
            case BLUE_EYES_TOON_DRAGON:
                cost = 500;
                break;
            case PANTHER_WARRIOR:
            case INSECT_QUEEN:
                if (!Ov002_CountTributableMonstersExcept(
                            player,
                            (unsigned short)((unsigned char)player | ((unsigned char)slot << 8)))) {
                    return 0;
                }
                break;
            }
        }
        if (otherSpellImmune <= 0) {
            int cards = Ov002_CountActiveCardsOf(opponent, GRAVEKEEPERS_SERVANT, -1);
            if (DUEL.players[player & 1].deckCount < cards) {
                goto cannotAttack;
            }
        }
        {
            int tolls = Ov002_CountActiveCardsExceptSides(TOLL, player, spellImmunity);
            int threshold = tolls * 500 + cost;
            if (DUEL.players[player & 1].lifePoints <= threshold) {
                goto cannotAttack;
            }
        }
    }
    return 1;
cannotAttack:
    if (player == LOCAL_PLAYER) {
        ACTION_BLOCK_REASON = MESSAGE_CANNOT_ATTACK;
    }
    return 0;
}
