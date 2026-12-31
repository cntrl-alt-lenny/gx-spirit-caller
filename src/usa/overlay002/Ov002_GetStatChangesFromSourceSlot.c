#include "../game/ov002_player_fields.h"
#include "../game/ov002_core.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsAncientGear(int id);

/* The ATK (low half) and DEF (high half) change that the card in the source slot gives the
 * monster whose stats are being worked out. Attributes are bits of stats->flags, stats->kind is
 * its type. */
u32 Ov002_GetStatChangesFromSourceSlot(Ov002CardStats *stats, int sourcePlayer, int sourceSlot,
        int player, int slot) {
    int id = Ov002_GetSlotCardId(sourcePlayer, sourceSlot);
    int attack = 0;
    int defense = 0;
    if (sourceSlot <= LAST_MONSTER_SLOT) {
        switch (id) {
        case HOSHININGEN:
            if (stats->flags & (1 << ATTR_LIGHT)) {
                attack += 500;
            }
            if (stats->flags & (1 << ATTR_DARK)) {
                attack -= 400;
            }
            break;
        case WITCH_S_APPRENTICE:
            if (stats->flags & (1 << ATTR_DARK)) {
                attack += 500;
            }
            if (stats->flags & (1 << ATTR_LIGHT)) {
                attack -= 400;
            }
            break;
        case STAR_BOY:
            if (stats->flags & (1 << 3)) {
                attack += 500;
            }
            if (stats->flags & (1 << 4)) {
                attack -= 400;
            }
            break;
        case LITTLE_CHIMERA:
            if (stats->flags & (1 << 4)) {
                attack += 500;
            }
            if (stats->flags & (1 << 3)) {
                attack -= 400;
            }
            break;
        case MILUS_RADIANT:
            if (stats->flags & (1 << 5)) {
                attack += 500;
            }
            if (stats->flags & (1 << ATTR_WIND)) {
                attack -= 400;
            }
            break;
        case BLADEFLY:
            if (stats->flags & (1 << ATTR_WIND)) {
                attack += 500;
            }
            if (stats->flags & (1 << 5)) {
                attack -= 400;
            }
            break;
        case FAIRY_KING_TRUESDALE:
            if (stats->kind == 13 && player == sourcePlayer) {
                if (gOv002_Duel.players[sourcePlayer & 1].slots[sourceSlot].battlePosition != 0) {
                    attack += 500;
                    defense += 500;
                }
            }
            break;
        case COMMAND_KNIGHT:
            if (stats->kind == 15 && player == sourcePlayer) {  /* Warrior */
                attack += 400;
            }
            break;
        case 0x1483:
            if (sourcePlayer != player && player == TURN.turnPlayer &&
                    TURN.phase == BATTLE_PHASE) {
                attack -= 300;
            }
            break;
        case 0x16ab:
            if (sourcePlayer == player && (stats->flags & (1 << 3))) {
                attack += 200;
            }
            break;
        case 0x1822:
            if (sourcePlayer != player &&
                    Ov002_SlotHasEffect(sourcePlayer, sourceSlot, id) != 0) {
                attack -= 300;
            }
            break;
        case HARPIE_LADY_1:
            if (stats->flags & (1 << ATTR_WIND)) {
                attack += 300;
            }
            break;
        case 0x185e:
            if (sourcePlayer != player &&
                    Ov002_SlotHasEffect(sourcePlayer, sourceSlot, id) != 0) {
                attack -= 500;
            }
            break;
        case 0x18af:
            if (sourcePlayer != player &&
                    Ov002_SlotHasEffect(sourcePlayer, sourceSlot, id) != 0) {
                attack -= 700;
                defense -= 700;
            }
            break;
        case BATTERYMAN_C:
            /* +500 ATK if no face-up copy is in defence position, +500 DEF if none in attack. */
            if (sourcePlayer == player && stats->kind == 7) {
                int i;
                char *row = ROW_BYTES(player);
                int counts[2] = {0, 0};
                for (i = 0; i <= LAST_MONSTER_SLOT; i++, row += sizeof(Ov002Slot)) {
                    if (Ov002_GetSlotCardId(player, i) == BATTERYMAN_C &&
                            CURSOR_SLOT(row).faceUp != 0) {
                        counts[CURSOR_SLOT(row).battlePosition]++;
                    }
                }
                if (counts[1] == 0) {
                    attack += 500;
                }
                if (counts[0] == 0) {
                    defense += 500;
                }
            }
            break;
        }
    }
    if (sourceSlot >= FIRST_BACK_ROW &&
            (stats->mask24 & ((player != sourcePlayer) + 1)) <= 0) {
        switch (id) {
        case LIGHTNING_BLADE:
            if (stats->flags & (1 << 3)) {
                attack -= 500;
            }
            break;
        case THE_A_FORCES:
            if (stats->kind == 15 && player == sourcePlayer) {
                attack += Ov002_CountFaceUpMonstersOfType(player, 15) * 200; /* Warriors */
                attack += Ov002_CountFaceUpMonstersOfType(player, 18) * 200; /* Spellcasters */
            }
            break;
        case YELLOW_LUSTER_SHIELD:
            if (player == sourcePlayer) {
                defense += 300;
            }
            break;
        case BANNER_OF_COURAGE:
            if (player == sourcePlayer && player == TURN.turnPlayer &&
                    TURN.phase == BATTLE_PHASE) {
                attack += 200;
            }
            break;
        case ANCIENT_GEAR_CASTLE:
            if (Card_IsAncientGear(Ov002_GetSlotCardId(player, slot)) != 0) {
                attack += 300;
            }
            break;
        }
    }
    if (sourceSlot >= FIRST_BACK_ROW &&
            (stats->mask28 & ((player != sourcePlayer) + 1)) <= 0) {
        if (id == AQUA_CHORUS && Ov002_CountOtherFaceUpMonstersWithSameName(player, slot) != 0) {
            attack += 500;
            defense += 500;
        }
    }
    return (u16)attack | ((u32)(u16)defense << 16);
}
