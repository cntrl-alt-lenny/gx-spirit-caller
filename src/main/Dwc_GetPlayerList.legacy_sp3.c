/* Dwc_GetPlayerList: give the numbers of the players in the match, and return how many they are. In
 * a match of type HOST or JOIN only the players that belong to it already count. */
#include "game/dwc_session.h"

extern int DwcMatch_GetAidList(unsigned char **playerIds);
extern int DwcMatch_GetPlayerList(unsigned char **playerIds);

int Dwc_GetPlayerList(unsigned char **playerIds) {
    if (gDwcControl == 0) {
        return 0;
    }
    *playerIds = gDwcControl->match.playerIds;
    if (gDwcControl->match.type == DWC_MATCH_HOST || gDwcControl->match.type == DWC_MATCH_JOIN) {
        return DwcMatch_GetAidList(playerIds);
    } else {
        return DwcMatch_GetPlayerList(playerIds);
    }
}
