#include "../game/ov002_duel_link.h"

extern int Link_IsConnected(void);

int Ov002_IsDuelLinkConnected(void) {
    return Link_IsConnected();
}
