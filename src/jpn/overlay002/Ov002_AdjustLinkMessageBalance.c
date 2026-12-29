#include "../game/ov002_turn.h"
#include "../game/ov002_duel_link.h"

void Ov002_AdjustLinkMessageBalance(int message, int sending) {
    switch (message) {
    case LINK_RESULT:
    case LINK_RESULT_ACK:
    case LINK_COMMAND:
    case LINK_COMMAND_ACK:
    case LINK_ASK_EVENT_REPLY:
    case LINK_PASS_EVENT:
    case LINK_EVENT_REPLY:
    case LINK_ASK_CHAIN_REPLY:
    case LINK_PASS_CHAIN:
    case LINK_CHAIN_REPLY:
    case LINK_BEGIN_PLACEMENT:
    case LINK_PLACEMENT_ACK:
    case LINK_RESOLVE:
    case LINK_RESOLVED:
    case LINK_CHOOSE:
    case LINK_CHOSEN:
    case LINK_START:
    case LINK_STARTED:
    case LINK_REQUEST:
    case LINK_ANSWER:
        if (sending != 0) {
            gOv002_LinkState.balance++;
        } else {
            gOv002_LinkState.balance--;
        }
        break;
    }
}
