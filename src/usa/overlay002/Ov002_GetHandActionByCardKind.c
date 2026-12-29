#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_summon_rules.h"

/* The Chosen One takes three hand cards: a monster that can be Special Summoned, then two different cards
 * that are no monsters. choiceCount counts the cards chosen so far, targets holds their places in the hand. */
int Ov002_GetHandActionByCardKind(int player, int area, int index) {
    Ov002Effect *effect = EFFECTS.effect;
    int id;
    int fits;

    if (player == effect->player && area == HAND) {
        id = DUEL.players[player & 1].hand[index].id;
        fits = 0;
        switch (effect->choiceCount) {
        case 0:
            if (Card_IsMonster(id) && Ov002_CanSpecialSummonCard(player, id)) {
                fits = 1;
            } else {
                fits = 0;
            }
            break;
        case 1:
            fits = Card_IsMonster(id) == 0;
            break;
        case 2:
            if (Card_IsMonster(id) == 0 && index != EFFECTS.effect->targets[1]) {
                fits = 1;
            } else {
                fits = 0;
            }
            break;
        }
        if (fits) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
