#include "../game/dwc_friends.h"
#include "../game/status_text.h"
#include <nitro/os_format.h>

#include "../game/dwc_match.h"

extern void Dwc_FormatDelimitedPair(const char *key, const char *value, char *out, int sep);
extern int Dwc_AppendDelimitedPair(const char *key, const char *value, char *out, int sep);

extern char gDwcMatchNumberFormat[]; /* "%u" */
extern char gDwcMatchHostCapacityKey[]; /* "SCM" */
extern char gDwcMatchHostPlayerCountKey[]; /* "SCN" */

/* A host puts into its online status how many players it takes and has (itself included). */
int DwcMatch_PublishHostCapacity(void) {
    char number[12];
    char text[32];

    if (DWC_MATCH->matchType != DWC_MATCH_HOST) {
        return 0;
    }
    OS_SNPrintf(number, sizeof(number), gDwcMatchNumberFormat, DWC_MATCH->maxMembers + 1);
    Dwc_FormatDelimitedPair(gDwcMatchHostCapacityKey, number, text, '/');
    OS_SNPrintf(number, sizeof(number), gDwcMatchNumberFormat, DWC_MATCH->peerCount + 1);
    Dwc_AppendDelimitedPair(gDwcMatchHostPlayerCountKey, number, text, '/');
    OS_SNPrintf(number, sizeof(number), gDwcMatchNumberFormat, DWC_MATCH_VERSION);
    Dwc_AppendDelimitedPair(gDwcStatusVersionKey, number, text, '/');
    return DwcFriends_SetPresence(6, text, 0);
}
