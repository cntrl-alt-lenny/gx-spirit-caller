#ifndef GAME_PROFILE_SEARCH_TEXT_H_
#define GAME_PROFILE_SEARCH_TEXT_H_

extern char gGpiSearchFileName[12];
extern char gGpiSearchSocketCreateError[40];
extern char gGpiSearchNonBlockingError[52];
extern char gGpiSearchHostErrorText[48];
extern char gGpiSearchAddressAssertText[32];
extern char gGpiSearchSocketConnectError[40];
extern char gGpiSearchCountAssertText[32];
extern char gGpiSearchIndexAssertText[32];
extern char gGpiSearchConnectionName[4];
extern char gGpiSearchConnectError[44];
extern char gGpiSearchReadErrorMessage[44];
extern char gGpiSearchReadError[40];
/* Keys that are sent */
extern char gGpiSearchCommandKey[12];    /* \search\ */
extern char gGpiSearchProfileIdKey[12];    /* \profileid\ */
extern char gGpiSearchNamespaceIdKey[16];    /* \namespaceid\ */
extern char gGpiSearchNickKey[8];    /* \nick\ */
extern char gGpiSearchUniqueNickKey[16];    /* \uniquenick\ */
extern char gGpiSearchEmailKey[8];    /* \email\ */
extern char gGpiSearchFirstNameKey[12];    /* \firstname\ */
extern char gGpiSearchLastNameKey[12];    /* \lastname\ */
extern char gGpiSearchIcqUinKey[12];    /* \icquin\ */
extern char gGpiSearchSkipKey[8];    /* \skip\ */
extern char gGpiSearchValidRequest[8];    /* \valid\ */
extern char gGpiSearchPassKey[8];    /* \pass\ */
extern char gGpiSearchProductPlayersIdKey[12];    /* \productid\ */
extern char gGpiSearchCheckRequest[8];    /* \check\ */
extern char gGpiSearchNewUserKey[12];    /* \newuser\ */
extern char gGpiSearchNewUserProductIdKey[12];    /* \productID\ */
extern char gGpiSearchCdKeyKey[8];    /* \cdkey\ */
extern char gGpiSearchZeroText[4];    /* 0 */
extern char gGpiSearchGameNameKey[12];    /* \gamename\ */
extern char gGpiSearchFinalTag[8];    /* \final\ */
/* Keys that are received */
extern char gGpiSearchResultsDoneKey[8];    /* bsrdone */
extern char gGpiSearchReplyMoreKey[8];    /* more */
extern char gGpiSearchResultKey[4];    /* bsr */
extern char gGpiSearchNickReplyKey[8];    /* nick */
extern char gGpiSearchUniqueNickReplyKey[12];    /* uniquenick */
extern char gGpiSearchLastNameReplyKey[12];    /* lastname */
extern char gGpiSearchEmailField[8];    /* email */
extern char gGpiSearchNrKey[4];    /* nr */
extern char gGpiSearchPlayerKey[4];    /* psr */
extern char gGpiSearchReplyStatusKey[8];    /* status */
extern char gGpiSearchStatusCodeKey[12];    /* statuscode */
extern char gGpiSearchCurReplyKey[4];    /* cur */
extern char gGpiSearchPidKey[8];    /* \pid\ */
extern char gGpiSearchNewUserReplyKey[4];    /* nur */
extern char gGpiSearchOthersDoneKey[8];    /* odone */
extern char gGpiSearchOtherKey[4];    /* o */
extern char gGpiSearchReplyFirstNameKey[8];    /* first */
extern char gGpiSearchSuggestionsDoneKey[8];    /* usdone */

#endif /* GAME_PROFILE_SEARCH_TEXT_H_ */
