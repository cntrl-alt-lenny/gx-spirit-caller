#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov002Effect *other);
extern int Ov002_CanActivateHandAgainstEffect(int player, int index, Ov002Effect *other);
extern int Ov002_GetAreaViewMask(int player, int area);
extern int Ov002_GetAreaEffectMask(int player, int area);

/* The actions, one bit each, that the choosing player has for a card while replying to an event. */
int Ov002_GetEventActionMask(int player, int area, u32 index) {
    int actions = 0;

    switch (area) {
    case HAND:
        if (index >= DUEL.players[player & 1].handCount) {
            return 0;
        }
        if (TURN.selectionPlayer == player) {
            if (Ov002_CanActivateHandAgainstEffect(player, index, 0) != 0) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
        break;
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        actions |= Ov002_GetAreaViewMask(player, area);
        actions |= Ov002_GetAreaEffectMask(player, area);
        break;
    default:
        if (Ov002_CanActivateSlotAgainstEffect(TURN.selectionPlayer, player, area + index, 0) !=
                0) {
            actions |= 1 << ACTION_ACTIVATE;
        }
        break;
    }
    return actions;
}
