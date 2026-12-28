#include "../game/ov002_effects.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"
#include "game/ov002_effect_cards.h"

/* ov002_decision_cards.h has these, but it cannot be included with ov002_effect_cards.h. */
enum { ROYAL_DECREE = 0x1302, SPELL_CANCELLER = 0x15da, SKILL_DRAIN = 0x166c,
    CYBER_BLADER = 0x1955 };

/* What is negated on the field. The arrays are indexed by the player whose cards are negated. */
struct State {
    int trapsNegated[2];            /* 1: all Traps; 2: all but Royal Decree */
    int spellsNegated[2];
    int monsterEffectsNegated[2];   /* 1, or the serial of the card that negates */
    int flipEffectsNegated;
    int continuousTrapsNegated;
    int continuousSpellsNegated;
    int fieldSpellsNegated;
    int equipsNegated;
    int defenceMonstersNegated;
};

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_GetLowestActiveSerial(int cardId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsSlotProhibited(int player, int slot);
extern int Ov002_CountSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountFaceUpCardsOf(int player, int id);

void Ov002_CollectEffectNegationFlags(struct State *state) {
    int player, slot, minimum, offset;
    char *row;
    int other, selected, id;

    state->flipEffectsNegated = 0;
    state->trapsNegated[0] =
            Ov002_SlotHasEffectValue(0, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 2) |
            Ov002_SlotHasEffect(1, PLAYER_EFFECTS, TRIANGLE_ECSTASY_SPARK);
    state->trapsNegated[1] =
            Ov002_SlotHasEffectValue(1, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 2) |
            Ov002_SlotHasEffect(0, PLAYER_EFFECTS, TRIANGLE_ECSTASY_SPARK);
    state->spellsNegated[0] =
            Ov002_SlotHasEffectValue(0, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 2);
    state->spellsNegated[1] =
            Ov002_SlotHasEffectValue(1, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 2);
    state->monsterEffectsNegated[0] =
            Ov002_SlotHasEffectValue(0, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 1);
    state->monsterEffectsNegated[1] =
            Ov002_SlotHasEffectValue(1, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 1);
    state->continuousTrapsNegated = Ov002_SlotHasEffect(0, PLAYER_EFFECTS, METAL_DETECTOR);
    state->continuousSpellsNegated = Ov002_SlotHasEffect(0, PLAYER_EFFECTS, MYSTIC_PROBE);
    state->fieldSpellsNegated = Ov002_SlotHasEffect(0, PLAYER_EFFECTS, WORLD_SUPPRESSION);
    state->equipsNegated = Ov002_SlotHasEffect(0, PLAYER_EFFECTS, ARMORED_GLASS);
    state->defenceMonstersNegated = Ov002_SlotHasEffect(0, PLAYER_EFFECTS, GORGON_S_EYE);
    if (Ov002_CountActiveCards(SKILL_DRAIN)) {
        int serial = Ov002_GetLowestActiveSerial(SKILL_DRAIN);
        if (!state->monsterEffectsNegated[0]) state->monsterEffectsNegated[0] = serial;
        if (!state->monsterEffectsNegated[1]) state->monsterEffectsNegated[1] = serial;
    }
    minimum = 0;
    for (player = 0, offset = 0; player < 2; player++, offset += 16) {
        row = ROW_BYTES(player);
        other = 1 - player;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, row += sizeof(Ov002Slot)) {
            if (Ov002_GetSlotCardId(player, slot) == CYBER_BLADER && CURSOR_SLOT(row).faceUp &&
                    !(((CURSOR_SLOT(row).flags >> 1) | (CURSOR_SLOT(row).flags >> 2)) & 1) &&
                    !(TURN.leavingSlots & (1 << (slot + offset))) &&
                    !(state->defenceMonstersNegated && CURSOR_SLOT(row).battlePosition) &&
                    !Ov002_IsSlotProhibited(player, slot) &&
                    !Ov002_CountSlotLinksById(player, slot, 0x1a6d) &&
                    Ov002_CountMonsters(other) == 3) {
                if (!minimum || minimum > CURSOR_SLOT(row).serial) {
                    minimum = CURSOR_SLOT(row).serial;
                    selected = other;
                }
            }
        }
    }
    if (minimum) {
        if (!state->monsterEffectsNegated[selected] ||
                state->monsterEffectsNegated[selected] > minimum) {
            state->monsterEffectsNegated[selected] = 1;
            state->spellsNegated[selected] = 1;
            state->trapsNegated[selected] = 1;
        }
    }
    {
        int offset2;
        char *row2;
        int player2;
        for (player2 = 0, offset2 = 0; player2 < 2; player2++, offset2 += 16) {
            if (state->monsterEffectsNegated[player2]) continue;
            row2 = ROW_BYTES(player2);
            other = 1 - player2;
            for (slot = 0; slot <= LAST_MONSTER_SLOT; row2 += sizeof(Ov002Slot), slot++) {
                id = Ov002_GetSlotCardId(player2, slot);
                if (id && CURSOR_SLOT(row2).faceUp &&
                        !(((CURSOR_SLOT(row2).flags >> 1) | (CURSOR_SLOT(row2).flags >> 2)) &
                                1) &&
                        !(TURN.leavingSlots & (1 << (slot + offset2))) &&
                        !(state->defenceMonstersNegated && CURSOR_SLOT(row2).battlePosition) &&
                        !Ov002_IsSlotProhibited(player2, slot) &&
                        !Ov002_CountSlotLinksById(player2, slot, 0x1a6d) &&
                        !Ov002_SlotHasEffect(player2, slot, LEVEL_MODULATION)) {
                    switch (id) {
                    case 0x1296:
                        if (Ov002_CountEnabledSlotLinksById(player2, slot, 0x12d3)) {
                            state->trapsNegated[other] = 1;
                        } else {
                            state->trapsNegated[1] = 1;
                            state->trapsNegated[0] = 1;
                        }
                        break;
                    case FIEND_SKULL_DRAGON:
                        state->flipEffectsNegated = 1;
                        break;
                    case SPELL_CANCELLER:
                    case SILENT_SWORDSMAN_LV7:
                        state->spellsNegated[1] = 1;
                        state->spellsNegated[0] = 1;
                        break;
                    case 0x19c6:
                        state->continuousSpellsNegated = 1;
                        state->continuousTrapsNegated = 1;
                        break;
                    }
                }
            }
        }
    }
    if (!state->continuousSpellsNegated) {
        for (player = 0; player < 2; player++) {
            if (!state->spellsNegated[player] &&
                    Ov002_CountActiveCardsOf(player, 0x1760, -1)) {
                state->trapsNegated[1] = 1;
                state->trapsNegated[0] = 1;
            }
        }
    }
    if (state->continuousTrapsNegated) return;
    for (player = 0; player < 2; player++) {
        if (!state->trapsNegated[player] && Ov002_CountFaceUpCardsOf(player, ROYAL_DECREE)) {
            if (!state->trapsNegated[0]) state->trapsNegated[0] = 2;
            if (!state->trapsNegated[1]) state->trapsNegated[1] = 2;
        }
    }
    for (player = 0; player < 2; player++) {
        if (!state->trapsNegated[player]) {
            if (Ov002_CountFaceUpCardsOf(player, IMPERIAL_ORDER)) {
                state->spellsNegated[1] = 1;
                state->spellsNegated[0] = 1;
            }
            if (Ov002_CountFaceUpCardsOf(player, 0x1765)) {
                state->spellsNegated[1] = 1;
                state->spellsNegated[0] = 1;
            }
            if (Ov002_CountFaceUpCardsOf(player, 0x1495)) state->equipsNegated = 1;
            if (Ov002_CountFaceUpCardsOf(player, 0x148e)) state->flipEffectsNegated = 1;
        }
    }
}
