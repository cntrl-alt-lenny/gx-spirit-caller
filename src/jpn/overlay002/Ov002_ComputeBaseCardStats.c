#include "game/ov002_effect_cards.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_core.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern int Card_GetAttack(int id);
extern int Card_GetDefence(int id);
extern int Card_IsHarpie(int id);
void Ov002_ComputeBaseCardStats(int side, int slot, Ov002CardStats *out) {
    u32 flags;
    int active;
    int swapped;
    int id;
    Ov002Node *e;
    int effect;
    u32 link;
    Ov002CardStats temp;
    id = gOv002_Duel.players[side & 1].slots[slot].card.id;
    flags = gOv002_Duel.players[side & 1].slots[slot].flags;
    active = gOv002_Duel.players[side & 1].slots[slot].active;
    active = active & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1);
    out->id = id;
    swapped = 0;
    out->baseAttack = Card_GetAttack(out->id);
    out->baseDefense = Card_GetDefence(out->id);
    if (gOv002_Duel.players[side & 1].slots[slot].active == 0) {
        return;
    }
    out->id = Ov002_GetSlotCardId(side, slot);
    switch (out->id) {
    case 0x120e:
        if (gOv002_Duel.players[side & 1].slots[slot].counter != 0) {
            if (gOv002_Duel.turnCount > gOv002_Duel.players[side & 1].slots[slot].counter) {
                out->baseAttack *= 2;
                out->baseDefense *= 2;
            } else {
                out->baseAttack = (out->baseAttack + 1) >> 1;
                out->baseDefense = (out->baseDefense + 1) >> 1;
            }
        }
        break;
    case EMBODIMENT_OF_APOPHIS:
        if (Ov002_IsTrapMonster(side, slot)) {
            out->baseAttack = 1600;
            out->baseDefense = 1800;
        }
        break;
    case GRADIUS_OPTION:
        swapped = 1;
        break;
    case METAL_REFLECT_SLIME:
        if (Ov002_IsTrapMonster(side, slot)) {
            out->baseDefense = 3000;
        }
        break;
    case 0x172f:
        if (Ov002_IsTrapMonster(side, slot)) {
            out->baseAttack = 1800;
            out->baseDefense = 500;
        }
        break;
    case STRONGHOLD_THE_MOVING_FORTRESS:
        if (Ov002_IsTrapMonster(side, slot)) {
            out->baseDefense = 2000;
        }
        break;
    case FUSILIER_DRAGON_THE_DUAL_MODE_BEAST:
        if (gOv002_Duel.players[side & 1].slots[slot].counter) {
            out->baseAttack /= 2;
            out->baseDefense /= 2;
        }
        break;
    case 0x1864:
        if (gOv002_Duel.players[side & 1].slots[slot].counter) {
            out->baseAttack = 2000;
        }
        break;
    case 0x18b0:
        if (active) {
            out->baseDefense = Ov002_CountRemovedByType(side, 6) * 700;
        }
        break;
    case KING_OF_THE_SKULL_SERVANTS:
        if (active) {
            int a = Ov002_CountInGraveByExactId(side, SKULL_SERVANT);
            out->baseAttack =
                    a * 1000 + Ov002_CountInGraveByExactId(side, KING_OF_THE_SKULL_SERVANTS) * 1000;
        }
        break;
    case 0x18b4:
    case UFOROID_FIGHTER:
        out->baseAttack = gOv002_Duel.players[side & 1].slots[slot].counter;
        out->baseDefense = gOv002_Duel.players[side & 1].slots[slot].counter;
        break;
    case 0x191b:
        if (active) {
            out->baseAttack = Ov002_CountRemovedByType(side, 9) * 1000;
        }
        break;
    case 0x19d2:
        if (gOv002_Duel.players[side & 1].slots[slot].counter) {
            int t = out->baseAttack;
            out->baseAttack = out->baseDefense;
            out->baseDefense = t;
        }
        break;
    case 0x1a1e:
        if (active && Ov002_CountFaceUpMonstersWhere(side, Card_IsHarpie) >= 2) {
            out->baseAttack *= 2;
            out->baseDefense *= 2;
        }
        break;
    case CHIMERATECH_OVERDRAGON:
        out->baseAttack = gOv002_Duel.players[side & 1].slots[slot].counter * 800;
        out->baseDefense = gOv002_Duel.players[side & 1].slots[slot].counter * 800;
        break;
    case 0x19ed:
        id = Ov002_GetEquippedSlot(side, slot);
        if (id != 0xffff) {
            Ov002_ComputeCardStats(id & 0xff, ((u16)id >> 8) & 0xff, &temp);
            out->baseAttack = temp.attack;
            out->baseDefense = temp.defense;
        }
        swapped = 1;
        break;
    }
    link = gOv002_Duel.players[side & 1].slots[slot].chain;
    while (link != 0) {
        e = &gOv002_Duel.nodes[link];
        int kind = e->kind;
        effect = e->pair;
        link = e->next;
        switch (kind) {
        case 2:
        case 4:
        case 5:
            switch (effect) {
            case SHIELD_SWORD:
            case 0x19f1:
                if (!swapped) {
                    int t = out->baseAttack;
                    out->baseAttack = out->baseDefense;
                    out->baseDefense = t;
                }
                break;
            case AMAZONESS_SPELLCASTER:
                out->baseAttack = e->value;
                break;
            case 0x1602:
            case 0x1608:
                e = &gOv002_Duel.nodes[link];
                out->baseAttack = e->value;
                e = &gOv002_Duel.nodes[e->next];
                out->baseDefense = e->value;
                link = e->next;
                break;
            case 0x1621:
                out->baseAttack = 200;
                break;
            }
        }
    }
}
