#include "game/ov002_ai_cards.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_slot_effects.h"

extern int Card_HasSameName(int first, int second);

/* The Parasite Paracide marker is checked against the copy in hand. */
int Ov002_FilterRequestedHandCard(int player, int area, int index) {
    int eligible;
    unsigned id;
    if (player == DUEL.requestPlayer && area == HAND) {
        id = DUEL.players[player & 1].hand[index].id;
        eligible = 1;
        switch (DUEL.replyValues[2]) {
        case MAJOR_RIOT:
        case DUST_TORNADO:
        case MONSTER_RELIEF:
        case 0x17c3:
            eligible = Ov002_CountListableCards(player, DUEL.replyValues[2], index);
            break;
        case D_D_DESIGNATOR:
            eligible = Card_HasSameName(id, DUEL.requestValues[1]);
            break;
        case 0x15dc:
        case GOOD_GOBLIN_HOUSEKEEPING:
            eligible = Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                               COPY(DUEL.players[player & 1].hand[index])) == 0;
            break;
        case ELEMENTAL_ABSORBER:
            eligible = Card_IsMonster(id);
            break;
        }
        if (eligible != 0) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
