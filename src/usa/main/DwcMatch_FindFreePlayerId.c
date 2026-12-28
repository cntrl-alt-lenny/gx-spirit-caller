#include "../game/dwc_match.h"

/* The lowest player id that no member of the match has; DWC_MATCH_MAX_PLAYERS if all are taken. */
int DwcMatch_FindFreePlayerId(void) {
    int i;
    unsigned char playerId;

    for (playerId = 0; playerId < DWC_MATCH_MAX_PLAYERS; playerId++) {
        for (i = 0; i <= DWC_MATCH->memberCount; i++) {
            if (playerId == DWC_MATCH->playerIds[i]) {
                break;
            }
        }
        if (i > DWC_MATCH->memberCount) {
            break;
        }
    }
    return playerId;
}
