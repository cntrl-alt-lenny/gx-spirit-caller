#pragma thumb on
#include "ov004_aoss.h"

void Ov004_ClearAossPoll(PollFd *poll) {
    poll->socket = 0;
    poll->events = 0;
    poll->revents = 0;
}
