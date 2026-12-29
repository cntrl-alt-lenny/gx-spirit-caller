#include "../game/ov002_duel_link.h"

enum { DUEL_LINK_CHANNEL = 5 };

extern int Link_Send(int channel, void *data, int size);

int Ov002_SendDuelLinkData(void *packet, int byteCount) {
    return Link_Send(DUEL_LINK_CHANNEL, packet, byteCount);
}
