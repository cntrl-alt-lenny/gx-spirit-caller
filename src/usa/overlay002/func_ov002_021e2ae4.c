#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);

void Ov002_BeginEventGroupKeepingEvents(void) {
    short request;
    int depth;

    if (EFFECTS.suppressEvents != 0) {
        return;
    }
    if (DUEL.linked == 0 || PLAYER_TYPE[DUEL.turnPlayer] != REMOTE_PLAYER) {
        depth = EFFECTS.eventDepth;
        EFFECTS.eventDepth = depth + 1;
        if (depth == 0) {
            EFFECTS.eventGroup++;
        }
    } else {
        request = 2;
        Ov002_SendLinkMessage(LINK_EVENT_GROUP, -1, &request, sizeof(request));
    }
}
