/* Counts back what Ov002_BeginEventGroup counted. In a linked duel, while the other
 * console's player has the turn, it sends link message 10 with 0 instead.
 * The member access keeps the base register plus offset of the original. */
#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_duel_link.h"
#include "../game/ov002_events.h"

#include "../game/ov002_chain.h"

void Ov002_EndEventGroup(void) {
    unsigned short local;
    if (gOv002_Chain.suppressEvents != 0) {
        return;
    }
    if (gOv002_Duel.linked == 0 ||
        gOv002_PlayerTypes[gOv002_Duel.turnPlayer] != 2) {
        gOv002_Chain.eventDepth--;
    } else {
        local = 0;
        Ov002_SendLinkMessage(10, -1, &local, 2);
    }
}
