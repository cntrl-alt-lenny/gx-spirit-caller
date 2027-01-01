#include "game/card_ids.h"
#include "game/ov002_turn_view.h"
#include "game/ov002_duel.h"
#include "game/ov002_effects.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_queue.h"
#include "game/ov002_recheck.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

extern int Card_GetSpellCounterLimit(int card);
extern int Card_HasUncappedCounters(int x);
void Ov002_SetSlotEffectsDisabled(int a, int b, int c) {
    int id;
    if (c == ((gOv002_Duel.players[a & 1].slots[b].flags >> SLOT_EFFECTS_DISABLED_BIT) & 1)) {
        return;
    }
    id = Ov002_GetSlotCardId(a, b);
    Ov002_QueueSetSlotFlag(a, b, SLOT_EFFECTS_DISABLED_BIT, c);
    if (gOv002_Duel.players[a & 1].slots[b].faceUp == 0) {
        return;
    }
    if (b <= LAST_MONSTER_SLOT) {
        if (c != 0) {
            switch (id) {
            case JINZO:
            case SPELL_CANCELLER:
            case 0x172e:
            case SILENT_SWORDSMAN_LV3:
            case SILENT_SWORDSMAN_LV5:
            case SILENT_SWORDSMAN_LV7:
            case SILENT_MAGICIAN_LV8:
            case CYBER_BLADER:
                if (++data_ov002_022d016c.recheckCount >= 10u) {
                    data_ov002_022d016c.recheckCount = 0;
                    Ov002_DestroySlotBySourceId(a, b, 0, 0);
                }
                break;
            case THE_LITTLE_SWORDSMAN_OF_AILE:
            case DARK_ARTIST:
            case GODDESS_OF_WHIM:
            case 0x1184:
            case SATELLITE_CANNON:
            case 0x1337:
            case LUMINOUS_SOLDIER:
            case MYSTICAL_BEAST_SERKET:
            case ZOMBYRA_THE_DARK:
            case 0x1482:
            case 0x1527:
            case EXARION_UNIVERSE:
            case 0x154d:
            case 0x1644:
            case EXODIA_NECROSS:
            case 0x164d:
            case 0x172b:
            case 0x1737:
            case 0x17c9:
            case 0x17ed:
            case RAGING_FLAME_SPRITE:
            case 0x1835:
            case 0x183b:
            case 0x188f:
            case 0x18ae:
            case WHITE_HORNS_D:
            case RAVIEL_LORD_OF_PHANTASMS:
            case HELIOS_DUO_MEGISTUS:
            case HELIOS_TRIS_MEGISTUS:
                Ov002_QueueRemoveSlotEffect(a, b, id, 1);
                break;
            case MUCUS_YOLK:
                Ov002_QueueUpdateEffectNodeToClear(a, b, id, 1);
                break;
            case PUMPKING_THE_KING_OF_GHOSTS:
                Ov002_QueueSetSlotFlag(a, b, SLOT_EFFECT_MARK_BIT, 0);
                Ov002_QueueRemoveSlotEffect(a, b, id, 1);
                break;
            case 0x120e:
            case COPYCAT:
            case THE_WINGED_DRAGON_OF_RA:
            case 0x1654:
            case 0x1688:
            case FUSILIER_DRAGON_THE_DUAL_MODE_BEAST:
            case 0x1864:
            case 0x18b4:
            case UFOROID_FIGHTER:
            case CHIMERATECH_OVERDRAGON:
            case ULTIMATE_TYRANNO:
                Ov002_QueueSetSlotCounter(a, b, 0);
                break;
            case GRADIUS_OPTION:
            case ELEMENTAL_HERO_TEMPEST:
                Ov002_QueueRemoveFieldLinksFromSlot(a, b);
                break;
            case SLATE_WARRIOR:
                Ov002_QueueSetSlotFlag(a, b, SLOT_EFFECT_MARK_BIT, 0);
                break;
            case RELINQUISHED:
            case THOUSAND_EYES_RESTRICT:
            case CYBERDARK_HORN:
            case CYBERDARK_EDGE:
            case CYBERDARK_KEEL:
            case CYBERDARK_DRAGON:
                Ov002_DestroyLinkedSlotsByKind(a, b, CAPTURE_LINK);
                break;
            case 0x12a6:
                Ov002_DestroyLinkedSlotsByKind(a, b, 12);
                break;
            case 0x1a1d:
                Ov002_QueueRemoveSlotEffect(a, b, id, 1);
                Ov002_QueueSetSlotCounter(a, b, 0);
                break;
            }
        }
    } else {
        switch (id) {
        case ROYAL_DECREE:
        case IMPERIAL_ORDER:
        case THE_EMPEROR_S_HOLIDAY:
            if (++data_ov002_022d016c.recheckCount >= 10u) {
                data_ov002_022d016c.recheckCount = 0;
                Ov002_DestroySlotBySourceId(a, b, 0, 0);
            }
            break;
        case PROHIBITION:
            if (c == 0) {
                Ov002_RefreshProhibitionExceptions(a, b);
            }
            break;
        case NINJITSU_ART_OF_DECOY:
        case XING_ZHEN_HU:
            if (c != 0) {
                Ov002_QueueRemoveFieldLinksFromSlot(a, b);
            }
            break;
        }
    }
    if (c != 0) {
        if (Card_GetSpellCounterLimit(id) != 0) {
            int v = gOv002_Duel.players[a & 1].slots[b].counter;
            if (v != 0) {
                Ov002_QueueChangeCappedCounters(a, b, -v);
            }
        } else if (Card_HasUncappedCounters(id) != 0) {
            int v = gOv002_Duel.players[a & 1].slots[b].counter;
            if (v != 0) {
                Ov002_QueueChangeUncappedCounters(a, b, -v);
            }
        }
    }
}
