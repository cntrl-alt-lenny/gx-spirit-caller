#include "../game/ov002_chain.h"

int Ov002_CanReplyToChainLink(Ov002Effect *link) {
    int event = link->event;

    if (event == 0x22) {
        return 0;
    }
    switch (link->id) {
    case LAST_WILL:
    case RETURN_OF_THE_DOOMED:
    case DIMENSIONHOLE:
    case 0x1449:
    case 0x144c:
    case 0x1452:
    case THE_FORGIVING_MAIDEN:
    case SUPER_REJUVENATION:
    case INTERDIMENSIONAL_MATTER_TRANSPORTER:
    case 0x1a02:
    case 0x1a7a:
        if (link->category == 2) {
            return 0;
        }
        break;
    case JIGEN_BAKUDAN:
    case REVIVAL_JAM:
    case 0x188f:
    case FUTURE_FUSION:
        if (event == 2) {
            return 0;
        }
        break;
    }
    return 1;
}
