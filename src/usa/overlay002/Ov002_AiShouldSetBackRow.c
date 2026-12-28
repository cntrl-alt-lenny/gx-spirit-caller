#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_field.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountInHand(int player, int cardId);

/* Yes with certain cards active or a face-down Morphing Jar. Otherwise checkHand is needed: yes with
 * 7 or more cards or Uria in hand, or with fewer than two back-row cards Set this turn. */
int Ov002_AiShouldSetBackRow(int player, int checkHand) {
    int justSet = 0;
    int i;

    if (Ov002_CountActiveCardsOf(player, MAGE_POWER, -1)) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(player, CATHEDRAL_OF_NOBLES, -1)) {
        return 1;
    }
    if (Ov002_CountActiveCardsOf(player, 0x1a6f, -1)) {
        return 1;
    }
    for (i = 0; i < MONSTER_SLOTS; i++) {
        if (SLOT(player, i).faceUp != 0) {
            continue;
        }
        switch (SLOT(player, i).card.id) { /* a plain if does not match */
        case MORPHING_JAR:
            return 1;
        default:
            break;
        }
    }
    if (checkHand == 0) {
        return 0;
    }
    if (DUEL.players[player & 1].handCount >= 7) {
        return 1;
    }
    if (Ov002_CountInHand(player, URIA_LORD_OF_SEARING_FLAMES)) {
        return 1;
    }
    for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
        if (SLOT(player, i).card.id != 0 && SLOT(player, i).faceUp == 0 &&
                ((SLOT(player, i).flags >> 20) & 1)) { /* SLOT_SET_THIS_TURN */
            justSet++;
        }
    }
    return justSet < 2;
}
