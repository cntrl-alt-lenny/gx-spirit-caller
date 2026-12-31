/* At the first level, clear eventCount and awaitingReply and increase eventGroup
 * by one. In a linked duel, while the other console's player has the turn, it sends link message 10
 * with 1 instead. Ov002_EndEventGroup counts back.
 * The condition is written the way round that keeps the original order of the two branches. */
#include "../game/ov002_duel.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_duel_link.h"
#include "../game/ov002_events.h"

void Ov002_BeginEventGroup(void) {
    unsigned short local;
    if (gOv002_Chain.suppressEvents != 0) {
        return;
    }
    if (gOv002_Duel.linked == 0 ||
        gOv002_PlayerTypes[gOv002_Duel.turnPlayer] != 2) {
        int old = gOv002_Chain.eventDepth;
        gOv002_Chain.eventDepth = old + 1;
        if (old != 0) {
            return;
        }
        gOv002_Chain.eventCount = 0;
        gOv002_Chain.awaitingReply = 0;
        gOv002_Chain.eventGroup++;
    } else {
        local = 1;
        Ov002_SendLinkMessage(10, -1, &local, 2);
    }
}
