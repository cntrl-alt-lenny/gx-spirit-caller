#ifndef GAME_DWC_MATCH_DATA_H_
#define GAME_DWC_MATCH_DATA_H_

extern char gDwcMatchSearchFilterFormat[88];
extern char gDwcMatchInitStateRejectText[12];    /* "Init state" */
extern char gDwcMatchServerFullReason[12];    /* "Server full" */
extern char gDwcMatchUnknownAttemptText[24];    /* "Unknown connect attempt" */
extern char gDwcMatchNumberFormat[4];    /* "%u" */
/* chances by place in the list: 3, 3, 2, 2, 1, 1 */
extern const int gDwcMatchServerPickWeights[];
extern char gDwcMatchHostCapacityKey[4];    /* "SCM" */
extern char gDwcMatchHostPlayerCountKey[4];    /* "SCN" */
extern char gDwcMatchFilterFormat[12];    /* "%s and (%s)" */
extern char gDwcMatchPidFilterFormat[8];    /* "%s = %u" */
extern char gDwcMatchMaxMembersKey[4];    /* "FME": must equal maxMembers */
extern char gDwcMatchCommandHeaderFormat[8];
extern char gDwcMatchGpcmTag[8];
extern char gDwcMatchMatTag[4];
extern char gDwcMatchNextNumberFormat[4];    /* "/%u" */
extern char gDwcMatchFilterJoinText[8];    /* " and ()" */
extern char gDwcMatchMessageTag[4];    /* "MAT" */

#endif /* GAME_DWC_MATCH_DATA_H_ */
