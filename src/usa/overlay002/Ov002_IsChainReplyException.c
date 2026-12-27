#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

int Ov002_IsChainReplyException(u16 *linkId, int replyId) {
    switch (*linkId) {
    case 0x17bc:
        return 1;
    default:
        switch (replyId) {
        case EMERGENCY_PROVISIONS:
        case BARREL_BEHIND_THE_DOOR:
        case TRAP_OF_BOARD_ERASER:
        case SERIAL_SPELL:
        case RING_OF_DEFENSE:
        case TREASURE_MAP:
        case CHAIN_STRIKE:
        case MIRACULOUS_REBIRTH:
        case MYSTICAL_WIND_TYPHOON:
        case CHAIN_HEALING:
        case CHAIN_DETONATION:
        case ACCUMULATED_FORTUNE:
            return 1;
        default:
            return 0;
        }
    }
}
