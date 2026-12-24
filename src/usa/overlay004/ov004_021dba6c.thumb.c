#pragma thumb on
#include "ov004_aoss.h"

void Ov004_AossFdZero(AossPoll *poll) {
    poll->socket = 0;
    poll->events = 0;
    poll->result = 0;
}
