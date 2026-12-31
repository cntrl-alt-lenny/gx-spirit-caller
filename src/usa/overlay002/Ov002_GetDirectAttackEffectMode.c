#include "../game/ov002_player_fields.h"
#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

/* Returns 0 for no direct attack by an effect, 1 if the monster may attack directly and 2 if it
 * attacks directly without choosing. With includeOwn 0 most of the card's own rules are skipped. */
int Ov002_GetDirectAttackEffectMode(int player, int slot, int includeOwn) {
    int immunity = Ov002_GetTrapImmunityMask(player, slot);
    int id;
    if (Ov002_PassesDirectAttackRestrictions(player, slot) == 0) return 0;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, TOON_DEFENSE) != 0) return 2;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, ASTRAL_BARRIER) != 0) return 2;
    if ((immunity & 2) <= 0) {
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, ABSOLUTE_END) != 0) return 2;
    }
    id = Ov002_GetSlotCardId(player, slot);
    if (id == 0x14fe && includeOwn != 0) {
        u32 flags = FLAGS(PLAYER_OFFSET(player), slot);
        u32 faceUp = ACTIVE(PLAYER_OFFSET(player), slot);
        if (EFFECT_ACTIVE(faceUp, flags)) return 2;
    }
    if (id == ULTIMATE_TYRANNO) {
        int row = PLAYER_OFFSET(player);
        int offset = SLOT_OFFSET(slot);
        /* Keep the byte offset for counter to match the indexed load. */
        u32 flags = FLAGS(row, slot);
        u32 faceUp = ACTIVE(row, slot);
        if (EFFECT_ACTIVE(faceUp, flags)) {
            if (*(int *)((char *)gOv002_Duel_SlotCounter + row + offset) != 0) {
                return 0;
            }
        }
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION) != 0) return 0;
    if (includeOwn != 0) {
        u32 flags = FLAGS(PLAYER_OFFSET(player), slot);
        u32 faceUp = ACTIVE(PLAYER_OFFSET(player), slot);
        if (EFFECT_ACTIVE(faceUp, flags)) {
            switch (id) {
            case 0x14fe:
                return 2;
            case 0x1129:
            case 0x1133:
            case 0x1134:
            case JINZO_7:
            case 0x118e:
            case 0x1221:
            case MUCUS_YOLK:
            case SERVANT_OF_CATABOLISM:
            case 0x1597:
            case 0x1598:
            case RAGING_FLAME_SPRITE:
            case SUBMARINEROID:
            case CYBERDARK_EDGE:
                return 1;
            case TOON_MASKED_SORCERER:
            case TOON_GEMINI_ELF:
            case TOON_CANNON_SOLDIER:
            case TOON_GOBLIN_ATTACK_FORCE:
                if (Ov002_HasFaceUpToonWorld(player) == 0) break;
                /* fall through */
            case MANGA_RYU_RAN:
            case TOON_MERMAID:
            case TOON_SUMMONED_SKULL:
            case BLUE_EYES_TOON_DRAGON:
            case TOON_DARK_MAGICIAN_GIRL:
                if (Ov002_HasFaceUpToon(1 - player) == 0) return 1;
                break;
            case GEAR_GOLEM_THE_MOVING_FORTRESS:
                if (Ov002_SlotHasEffect(player, slot,
                        GEAR_GOLEM_THE_MOVING_FORTRESS) != 0) return 1;
                break;
            case ALLIGATORS_SWORD_DRAGON:
                if (Ov002_HasNoLightDarkOrWindMonsterFaceUp(1 - player) != 0) return 1;
                break;
            case 0x15ba: {
                /* The opponent has an empty back row and Field Spell Zone, and only face-up
                 * monsters of at least 1600 ATK. */
                int other = 1 - player;
                int i;
                int empty = 1;
                Ov002CardWord *card = (Ov002CardWord *)((char *)&DUEL +
                        ((u32)(1 - player) % 2) * sizeof(Ov002Player) + 0x94);
                for (i = FIRST_BACK_ROW; i <= FIELD_SLOT;
                        i++, card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot))) {
                    if (card->id != 0) {
                        empty = 0;
                        break;
                    }
                }
                if (empty != 0) {
                    int j;
                    int ok;
                    Ov002CardWord *monster;
                    char *row = ROW_BYTES(other);
                    monster = &CURSOR_SLOT(row).card;
                    ok = 1;
                    for (j = 0; j <= LAST_MONSTER_SLOT; j++,
                            monster = (Ov002CardWord *)((char *)monster + sizeof(Ov002Slot)),
                            row += sizeof(Ov002Slot)) {
                        if (monster->id != 0) {
                            if (CURSOR_SLOT(row).faceUp == 0 ||
                                    Ov002_GetSlotAttack(other, j) < 1600) {
                                ok = 0;
                                break;
                            }
                        }
                    }
                    if (ok != 0) return 1;
                }
                break;
            }
            case 0x1705:
                if (Ov002_IsCurrentFieldSpell(UMI) != 0) return 1;
                break;
            case 0x1701:
            case 0x1747: {
                /* These also need an empty opposing back row and Field Spell Zone. */
                int i;
                int empty = 1;
                Ov002CardWord *card = (Ov002CardWord *)((char *)&DUEL +
                        ((u32)(1 - player) % 2) * sizeof(Ov002Player) + 0x94);
                for (i = FIRST_BACK_ROW; i <= FIELD_SLOT;
                        i++, card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot))) {
                    if (card->id != 0) {
                        empty = 0;
                        break;
                    }
                }
                if (empty == 0) break;
            }
                /* fall through */
            case 0x186d:
                if (Ov002_CountMonstersWithFilters(1 - player, 0, 1) == 0) return 1;
                break;
            case 0x1a01:
                if (Ov002_CountSpellsAndTrapsWithFilters(player, 0, 1, 1) != 0) return 1;
                break;
            case CYBER_TUTU: {
                /* Every opposing monster is face-up and has more ATK. */
                int i;
                Ov002CardWord *monster;
                char *row;
                int other = 1 - player;
                int ok = 1;
                row = ROW_BYTES(other);
                monster = &CURSOR_SLOT(row).card;
                for (i = 0; i <= LAST_MONSTER_SLOT; i++,
                        monster = (Ov002CardWord *)((char *)monster + sizeof(Ov002Slot)),
                        row += sizeof(Ov002Slot)) {
                    if (monster->id != 0) {
                        if (CURSOR_SLOT(row).faceUp == 0 || Ov002_GetSlotAttack(other, i) <=
                                Ov002_GetSlotAttack(player, slot)) {
                            ok = 0;
                            break;
                        }
                    }
                }
                if (ok != 0) return 1;
                break;
            }
            case 0x1a41: {
                /* An empty opposing back row. A Field Spell does not matter. */
                int i;
                int empty = 1;
                Ov002CardWord *card = (Ov002CardWord *)((char *)&DUEL +
                        ((u32)(1 - player) % 2) * sizeof(Ov002Player) + 0x94);
                for (i = FIRST_BACK_ROW; i < FIELD_SLOT;
                        i++, card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot))) {
                    if (card->id != 0) {
                        empty = 0;
                        break;
                    }
                }
                if (empty != 0) return 1;
                break;
            }
            case 0x1af1: {
                /* Both opposing zones facing this slot are empty. */
                char *row = ROW_BYTES(1 - player);
                if (((Ov002CardWord *)(row + SLOT_OFFSET(LAST_MONSTER_SLOT - slot) + 0x30))->id
                        == 0 &&
                        ((Ov002CardWord *)(row + SLOT_OFFSET(FIELD_SLOT - 1 - slot) + 0x30))->id
                        == 0) {
                    return 1;
                }
                break;
            }
            }
        }
    }
    if (Ov002_SlotHasEffect(player, slot, JOWLS_OF_DARK_DEMISE) != 0) return 1;
    if (Ov002_SlotHasEffect(player, slot, 0x15cf) != 0) return 1;
    if (Ov002_SlotHasEffect(player, slot, 0x169b) != 0) return 1;
    if (Ov002_SlotHasEffect(player, slot, DARK_SCORPION_COMBINATION) != 0) return 1;
    if (Ov002_SlotHasEffect(player, slot, DELTA_ATTACKER) != 0) return 1;
    if (Ov002_SlotHasEffect(player, slot, OVERPOWERING_EYE) != 0) return 1;
    if (Ov002_SlotHasEffect(player, slot, HERO_FLASH) != 0) return 1;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, OPTI_CAMOUFLAGE_ARMOR) != 0) return 1;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, SHOOTING_STAR_BOW_CEAL) != 0) return 1;
    return 0;
}
