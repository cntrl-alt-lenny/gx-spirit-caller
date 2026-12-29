#include "../game/ov002_duel_link.h"

enum { DUEL_LINK_CHANNEL = 5 };

extern int Link_Receive(int channel, void *out);

int Ov002_ReceiveDuelLinkData(void *buffer) {
    return Link_Receive(DUEL_LINK_CHANNEL, buffer);
}
