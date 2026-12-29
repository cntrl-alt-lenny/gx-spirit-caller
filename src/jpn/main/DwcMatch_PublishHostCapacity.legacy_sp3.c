#include <nitro/os_format.h>

#include "../game/dwc_match.h"

extern void Dwc_FormatDelimitedPair(const char *key, const char *value, char *out, int sep);
extern int Dwc_AppendDelimitedPair(const char *key, const char *value, char *out, int sep);
extern int DwcFriends_SetPresence(int status, char *statusString, char *locationString);

extern char gDwcMatchNumberFormat[]; /* "%u" */
extern char gDwcMatchHostCapacityKey[]; /* "SCM" */
extern char gDwcMatchHostPlayerCountKey[]; /* "SCN" */
extern unsigned int gDwcStatusVersionKey[1]; /* one word with the text "VER" */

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
    Dwc_AppendDelimitedPair((char *)gDwcStatusVersionKey, number, text, '/');
    return DwcFriends_SetPresence(6, text, 0);
}
