#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/card_text.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_slot_effects.h"

extern unsigned int Card_GetType(int id);

/* The Parasite Paracide marker is checked against the copy in hand. */
int Ov002_FilterHandDiscardOrSend(int player, int area, int index) {
    int monstersOnly, trapsOnly, spellsOnly, asCost, send, id;
    u16 flags;
    if (player == DUEL.requestPlayer && area == HAND) {
        flags = DUEL.requestValues[1];
        monstersOnly = flags & 1;
        trapsOnly = flags & 4;
        spellsOnly = flags & 8;
        asCost = flags & 16;
        send = flags & 32;
        id = DUEL.players[player & 1].hand[index].id;
        if (monstersOnly && Card_IsMonster(id) == 0) {
            return 0;
        }
        if (spellsOnly && Card_GetType(id) != CARD_TYPE_SPELL) {
            return 0;
        }
        if (trapsOnly && Card_GetType(id) != CARD_TYPE_TRAP) {
            return 0;
        }
        if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                    COPY(DUEL.players[player & 1].hand[index]))) {
            return 0;
        }
        if (asCost && send) {
            if (Ov002_GoesToGrave(COPY(DUEL.players[player & 1].hand[index])) == 0) {
                return 0;
            }
        }
        return PICK_TARGET_MASK;
    }
    return 0;
}
