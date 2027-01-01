#include "game/ov002_effects.h"
#include "game/card_ids.h"
#include "game/ov002_slot_effects.h"

void Ov002_ClearEffectsReferringToCopy(Ov002CardWord *card) {
    int copy = COPY_AT(card);
    int side, slot, index, next;
    Ov002Node *node;

    for (side = 0; side < 2; side++) {
        for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
            u32 faceUp = SLOT(side, slot).faceUp;
            if (faceUp != 0) {
                int id = SLOT(side, slot).card.id;
                switch (id) {
                case PROHIBITION: {
                    u32 flags = SLOT(side, slot).flags;
                    faceUp &= ~((flags >> SLOT_EFFECTS_DISABLED_BIT) & 1);
                    if (faceUp & ~SLOT_PENDING(flags)) {
                        Ov002_RemoveEffectsByPairAndValue(SLOT(side, slot).chain, (u16)id, copy, 1);
                    }
                } break;
                case DIFFERENT_DIMENSION_CAPSULE:
                    Ov002_RemoveEffectsByPairAndValue(SLOT(side, slot).chain, (u16)id, copy, 1);
                    break;
                case DIFFERENT_DIMENSION_GATE:
                    index = SLOT(side, slot).chain;
                    while (index != 0) {
                        node = &DUEL.nodes[index];
                        next = node->next;
                        if (node->effectId == id && node->kind == 3 &&
                                copy == ((u32)node->value >> 3)) {
                            node->value = 0;
                        }
                        index = next;
                    }
                    break;
                }
            }
        }
    }
    for (side = 0; side < 2; side++) {
        index = SLOT(side, PLAYER_EFFECTS).chain;
        while (index != 0) {
            node = &DUEL.nodes[index];
            next = node->next;
            if (node->kind < FIRST_LINK_KIND) {
                int currentCopy = COPY_AT(card);
                if (node->value == currentCopy) {
                    switch (node->effectId) {
                    case LIGHTFORCE_SWORD:
                    case TWIN_HEADED_BEHEMOTH:
                    case DARK_NECROFEAR:
                    case VAMPIRE_LORD:
                    case 0x156b:
                    case HELPOEMER:
                    case 0x17de:
                    case SEALED_GOLD_COFFER:
                    case SACRED_PHOENIX_OF_NEPHTHYS:
                    case 0x18bc:
                    case ELEMENTAL_HERO_NECROSHADE:
                    case HELIOS_DUO_MEGISTUS:
                    case HELIOS_TRIS_MEGISTUS:
                    case DESTINY_HERO_DASHER:
                    case 0x1a62:
                    case DESTINY_HERO_FEAR_MONGER:
                    case 0x1a9f:
                        Ov002_DeleteEffectNode(index);
                        break;
                    }
                } else if (currentCopy == ((u32)node->value >> 3)) {
                    switch (node->effectId) {
                    case DIMENSIONHOLE:
                    case INTERDIMENSIONAL_MATTER_TRANSPORTER:
                    case STRIKE_NINJA:
                    case 0x1a02:
                    case 0x1a7a:
                        Ov002_DeleteEffectNode(index);
                        break;
                    }
                }
            }
            index = next;
        }
    }
    Ov002_RemoveEffectsById(DUEL.records[copy].chain, LEVEL_CONVERSION_LAB, 1);
}
