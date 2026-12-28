#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_HasHandActivation(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_HasSpellZoneForCard(int player, int cardId);
extern int Ov002_IsActivationTimingAllowed(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CheckEffectActivation(Ov002Effect *self, Ov002Effect *other);

/* May this hand card or set back row card be activated now, in reply to other (or 0)? With
 * recorded events, self takes each event in turn until one allows it. */
int Ov002_CanPlayHandOrSetCard(Ov002Effect *self, Ov002Effect *other) {
    int allowed;
    u32 i;
    u32 slot;

    if (self->id == 0) {
        return 0;
    }
    if (self->player == DUEL_INFO.localPlayer) {
        DUEL.unk1d80 = 4;
    }
    self->category = 0;
    if (self->swapPlayer) {
        return 0;
    }
    if (self->slot == HAND) {
        if (Card_IsMonster(self->id)) {
            if (Card_HasHandActivation(self->id) == 0) {
                return 0;
            }
            if (self->id != COCOON_OF_EVOLUTION) {
                self->category = OFF_FIELD_TRIGGER;
            }
        } else if (Card_GetType(self->id) == CARD_TYPE_SPELL) {
            if (Ov002_HasSpellZoneForCard(self->player, self->id) == 0) {
                return 0;
            }
            if (DUEL.turnPlayer != self->player) {
                return 0;
            }
            if (Card_GetIcon(self->id) == 0) {
                if (DUEL.phase != MAIN_PHASE_1 && DUEL.phase != MAIN_PHASE_2) {
                    return 0;
                }
            }
            if (Ov002_CountActiveCards(ANTI_SPELL_FRAGRANCE) != 0) {
                return 0;
            }
        } else {
            /* Other hand cards need a player effect or card that lets them be used. */
            u32 event;

            allowed = 0;
            if (Ov002_HasSpellZoneForCard(self->player, self->id) == 0) {
                return 0;
            }
            if (Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, 0x14a5)) {
                allowed = 1;
            }
            if (Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, BUBBLE_ILLUSION)) {
                if (Ov002_SlotHasEffectValue(self->player, PLAYER_EFFECTS, BUBBLE_ILLUSION,
                        1) == 0) {
                    allowed = 1;
                }
            }
            if (BATTLE.other == self->player) {
                for (event = 0; event < EFFECTS.eventCount; event++) {
                    if (EFFECTS.events[event] == EVENT_ATTACK) {
                        if (Ov002_IsCardActiveAt(BATTLE.other, BATTLE.otherSlot, 0x18f5)) {
                            allowed = 1;
                        }
                    }
                }
            }
            if (allowed == 0) {
                return 0;
            }
        }
    } else {
        if (Card_IsMonster(self->id)) {
            return 0;
        }
        slot = self->slot;
        if (slot < FIRST_BACK_ROW) {
            return 0;
        }
        if (SLOT(self->player, slot).faceUp != 0) {
            return 0;
        }
        /* Set this turn, a card of icon 5 must wait, and so must a Trap unless the player has an
         * active Cathedral of Nobles. */
        if ((SLOT(self->player, slot).flags >> 20) & 1) {     /* SLOT_SET_THIS_TURN */
            if (Card_GetType(self->id) == CARD_TYPE_TRAP &&
                    Ov002_CountActiveCardsOf(self->player, CATHEDRAL_OF_NOBLES, -1) == 0) {
                if (self->player == DUEL_INFO.localPlayer) {
                    DUEL.unk1d80 = 1;
                }
                return 0;
            }
            if (Card_GetIcon(self->id) == 5) {
                if (self->player == DUEL_INFO.localPlayer) {
                    DUEL.unk1d80 = 1;
                }
                return 0;
            }
        }
    }
    if (EFFECTS.eventCount == 0) {
        if (Ov002_IsActivationTimingAllowed(self, other) &&
                Ov002_CheckEffectActivation(self, other)) {
            return 1;
        }
    } else {
        for (i = 0; i < EFFECTS.eventCount; i++) {
            self->event = EFFECTS.events[i];
            self->value = EFFECTS.details[i];
            if (Ov002_IsActivationTimingAllowed(self, other) &&
                    Ov002_CheckEffectActivation(self, other)) {
                return 1;
            }
        }
    }
    return 0;
}
