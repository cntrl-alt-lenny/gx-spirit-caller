#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern int Ov002_CanActivateSlotAgainstEffect(int player, int side, int zone, Ov002Effect *other);
extern int Ov002_CanActivateHandAgainstEffect(int player, int index, Ov002Effect *other);
extern int Ov002_GetAreaViewMask(int player, int area);

/* What the choosing player may do with a card in reply to the previous link, one bit per action. */
int Ov002_GetChainReplyActionMask(Ov002Effect *previousLink, int player, int area, u32 index) {
    int actions = 0;

    switch (area) {
    case HAND:
        if (index >= DUEL.players[player & 1].handCount) {
            return 0;
        }
        if (TURN.selectionPlayer == player) {
            if (Ov002_CanActivateHandAgainstEffect(player, index, previousLink) != 0) {
                actions |= 1 << ACTION_ACTIVATE;
            }
        }
        break;
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        actions |= Ov002_GetAreaViewMask(player, area);
        break;
    default:
        if (Ov002_CanActivateSlotAgainstEffect(TURN.selectionPlayer, player, area + index,
                    previousLink) != 0) {
            actions |= 1 << ACTION_ACTIVATE;
        }
        break;
    }
    return actions;
}
