#ifndef GAME_PROFILE_TEXT_H_
#define GAME_PROFILE_TEXT_H_

extern char gGpiOperationOutOfMemoryText[16];
extern char gGpiOutOfMemoryText[16];
extern char gGpiAuthAddCommand[12];    /* \authadd\ */
extern char gGpiSessionKeyTag[12];    /* \sesskey\ */
extern char gGpiFromProfileIdKey[16];    /* \fromprofileid\ */
extern char gGpiRecipientKey[4];
extern char gGpiMessageKey[8];    /* \msg\ */
extern char gGpiStringAssertText[16];
extern char gGpiStringLenAssertText[16];
extern char gGpiAppendIntFormat[4];    /* %d */
extern char gGpiRequestFinalTag[8];    /* \final\ */
extern char gGpiChallengeKey[12];    /* \challenge\ */
extern char gGpiUserIdKey[12];    /* \userid\ */
extern char gGpiProductIdKey[12];    /* \productid\ */
extern char gGpiGameNameKey[12];    /* \gamename\ */
extern char gGpiNamespaceIdKey[16];    /* \namespaceid\ */
extern char gGpiRequestIdOneField[8];    /* \id\1 */
extern char gGpiPortKey[8];    /* \port\ */
extern char gGpiNewUserTag[12];    /* \newuser\ */
extern char gGpiNewUserEmailKey[8];    /* \email\ */
extern char gGpiNewUserNickKey[8];    /* \nick\ */
extern char gGpiPasswordEncKey[16];    /* \passwordenc\ */
extern char gGpiCdKeyEncKey[12];    /* \cdkeyenc\ */
extern char gGpiGetProfileRequestText[24];    /* \getprofile\\sesskey\ */
extern char gGpiProfileIdKey[12];    /* \profileid\ */
extern char gGpiRequestIdKey[8];    /* \id\ */
extern char gGpiProfileFinalKey[8];    /* \final\ */
extern char gGpiInvalidProfileError[20];
extern char gGpiCreateSocketErrorText[40];
extern char gGpiSocketConnectError[40];
extern char gGpiKeyNotNullAssert[12];
extern char gGpiAssertValueNotNull[16];
extern char gGpiAssertCommandNotNull[16];
extern char gGpiLengthAssertText[8];
extern char gGpiDeleteBuddyTag[12];
extern char gGpiDeleteProfileIdKey[16];
extern char gGpiNumBuddiesAssertText[44];
extern char gGpiLogoutRequestTag[20];    /* \logout\\sesskey\ */
extern char gGpiCmLabel[4];
extern char gGpiInvalidOperationTypeLog[72];
extern char gGpiInvalidOperationTypeAssertText[4];
extern char gGpiOperationFileName[16];
extern char gGpiSocketValidAssertText[24];
extern char gGpiBytesReadAssertText[20];
extern char gGpiConnClosedAssertText[20];
extern char gGpiSocketReadErrorText[44];
extern char gGpiReceiveClosedLogFormat[36];
extern char gGpiReceiveTotalLogFormat[20];
extern char gGpiUpdateProfileCommand[24];
extern char gGpiUpdateUiCommandHeader[20];
extern char gGpiProfileIdAssertText[8];
extern char gGpiProfileFileName[16];
extern char gGpiDateKey[8];    /* \date\ */
extern char gGpiSignedMarker[12];    /* |signed| */
extern char gGpiStatusCodeTag[4];    /* |s| */
extern char gGpiStatusStringKey[8];    /* |ss| */
extern char gGpiLocationStringKey[8];    /* |ls| */
extern char gGpiIpKey[8];    /* |ip| */
extern char gGpiMessage101TextTag[4];    /* |l| */
extern char gGpiPongMessageText[4];    /* 1 */
extern char gGpiErrorProfileIdKey[8];    /* \pid\ */
extern char gGpiFatalKey[8];    /* \fatal\ */
extern char gGpiProofKey[8];    /* \proof\ */
extern char gGpiServerNotAuthenticError[32];
extern char gGpOutOfMemoryMessage[16];
extern char gGpiNewProfileReplyKey[8];
extern char gGpiUnexpectedDataText[48];
extern char gGpiNewProfileReplyIdKey[12];
extern char gGpiNewProfileMemoryErrorText[16];
extern char gGpiProfileOutOfMemoryText[16];
extern char gGpiBirthdayKey[12];
extern char gGpiNickKey[8];    /* \nick\ */
extern char gGpiProfileUniqueNickKey[16];    /* \uniquenick\ */
extern char gGpiEmailKey[8];    /* \email\ */
extern char gGpFirstNameKey[12];    /* \firstname\ */
extern char gGpiLastNameKey[12];    /* \lastname\ */
extern char gGpiHomepageKey[12];    /* \homepage\ */
extern char gGpiZipCodeKey[12];    /* \zipcode\ */
extern char gGpiCountryCodeKey[16];    /* \countrycode\ */
extern char gGpi_SexKey[8];    /* \sex\ */
extern char gGpIcqUinKey[12];    /* \icquin\ */
extern char gGpiAimKey[8];    /* \aim\ */
extern char gGpiPicKey[8];    /* \pic\ */
extern char gGpiOccKey[8];    /* \occ\ */
extern char gGpiIndKey[8];    /* \ind\ */
extern char gGpiIncKey[8];    /* \inc\ */
extern char gGpiMarKey[8];    /* \mar\ */
extern char gGpiChcKey[8];    /* \chc\ */
extern char gGpiI1Key[8];    /* \i1\ */
extern char gGpiProfileReplyTag[8];
extern char gGpiProfileUnexpectedDataError[48];
extern char gGpiAssertProfileIdPositive[16];
extern char gGpiInfoFileName[12];
extern char gGpiLongitudeKey[8];
extern char gGpiLatitudeKey[8];
extern char gGpiProfileLocationKey[8];
extern char gGpiPmaskKey[8];
extern char gGpiO1Key[8];
extern char gGpiInfoConnKey[8];
extern char gGpiProfileSignatureKey[8];
extern char gGpiRnReplyKey[8];    /* \rn\ */
extern char gGpiRnUnexpectedDataError[48];
extern char gGpiRnReplyMemoryErrorText[16];
extern char gGpiServerErrorTag[8];    /* "\\error\\" */
extern char gGpiErrorCodeKey[8];    /* "\\err\\" */
extern char gGpiErrorMessageKey[12];    /* "\\errmsg\\" */
extern char gGpiServerFatalKey[8];    /* "\\fatal\\" */
extern char gGpiTransferKey[8];    /* \xfer\ */
extern char gGpiTransferIdFormat[12];    /* %d %u %u */
extern char gGpiInitializeDebugText[36];
extern char gGpiCallbackNotNullAssert[32];
extern char gGpiCallbackFileName[16];
extern char gGpiCallbackArgAssertText[20];
extern char gGpiAlphanumericChars[64];
extern char gGpiConnectFileName[16];
extern char gGpiSocketCreateError[40];
extern char gGpiSocketNonBlockingError[52];
extern char gGpiSocketBindError[40];
extern char gGpiListenError[44];
extern char gGpiSocketAddressError[48];
extern char gGpiConnectionHostError[52];
extern char gGpiAddressAssertText[32];
extern char gGpiConnectSocketErrorText[40];
extern char gGpiConnectErrorDebugText[20];
extern char gGpiConnectCheckErrorText[56];
extern char gGpiConnectionRejectedText[24];
extern char gGpiConnectionAcceptedLog[24];
extern char gGpiConnectionRefusedError[40];
extern char gGpiConnectedAssertText[24];
extern char gGpiConnectStateAssertText[248];
extern char gGpiFileName[8];
extern char gGpiProcessConnectionAssertText[4];
extern char gGpiSessKeyKey[12];    /* \sesskey\ */
extern char gGpiNicksCommand[8];    /* \nicks\ */
extern char gGpiPlayerMatchCommand[12];    /* \pmatch\ */
extern char gGpiOthersCommand[12];    /* \others\ */
extern char gGpiUniqueSearchRequest[16];    /* \uniquesearch\ */
extern char gGpiPreferredNickKey[16];    /* \preferrednick\ */
extern char gGpiFirstNameField[12];    /* firstname */
extern char gGpiEmailValidReplyKey[4];    /* vr */
extern char gGpiNicksDoneKey[8];    /* ndone */
extern char gGpiPlayerSearchDoneKey[8];    /* psrdone */
extern char gGpiOthersReplyKey[8];    /* others */
extern char gGpiLastNameField[8];    /* last */
extern char gGpiSuggestedNicksReplyKey[4];    /* us */
extern char gGpiNickCountAssertText[32];
extern char gGpiServerBufferName[4];
extern char gGpiServerReadError[44];
extern char gGpiServerFinalDelimiter[8];    /* \final\ */
extern char gGpiCommandDebugFormat[12];
extern char gGpiServerMessagesOutOfMemoryText[16];
extern char gGpiServerMessageIdKey[8];    /* \id\ */
extern char gGpiNoMatchingOperationLog[40];
extern char gGpiKaTag[8];    /* \ka\ */
extern char gGpiUnsolicitedMessageLog[48];
extern char gGpiServerClosedErrorText[40];
extern char gGpiCallbackOutOfMemoryText[16];
extern char gGpiConnectionAssertText[20];
extern char gGpiAssertResultNotNoError[24];
extern char gGpiFatalValueAssertText[48];
extern char gGpiOperationConnectionAssertText[20];
extern char gGpiOperationConnectionValueAssertText[20];
extern char gGpiOperationAssertText[20];
extern char gGpiParseError[16];
extern char gGpiRemovePeerNotInListText[36];
extern char gGpiSocketSendErrorText[40];
extern char gGpiSendClosedLogFormat[36];
extern char gGpiTransferIdAssertText[12];
extern char gGpiTransferHeaderFormat[20];    /* \m\%d\xfer\%d %u %u */
extern char gGpiTransferResultEmptyText[4];    /* an empty string */
extern char gGpiTransferResultFormat[24];    /* \version\%d\result\%d */
extern char gGpiProfileNumberFormat[4];
extern char gGpiInvalidInfoError[16];
extern char gGpi_SexMaleValue[4];    /* 0 */
extern char gGpiSexFemale[4];    /* 1 */
extern char gGpiSexUnknownValue[4];    /* 2 */
extern char gGpiInvalidZipCodeError[20];
extern char gGpiInvalidSexError[16];
extern char gGpiCpuBrandIdKey[16];
extern char gGpiCpuSpeedKey[12];
extern char gGpiMemoryKey[12];
extern char gGpiVideoCard1RamKey[16];
extern char gGpiVideoCard2RamKey[16];
extern char gGpiConnectionIdKey[16];
extern char gGpiConnectionSpeedKey[20];
extern char gGpiHasNetworkKey[16];
extern char gGpiInvalidValueError[16];
extern char gGpiPasswordKey[12];    /* \password\ */
extern char gGpiInvalidCountryCodeError[24];
extern char gGpiVideoCard1StringKey[20];    /* \videocard1string\ */
extern char gGpiVideoCard2StringKey[20];    /* \videocard2string\ */
extern char gGpiOsStringKey[12];    /* \osstring\ */
extern char gGpiInvalidConnectionError[20];
extern char gGpiInvalidFirewallErrorText[20];
extern char gGpiNoSearchCriteriaError[20];
extern char gGpiValidDateAssertText[24];
extern char gGpiInvalidDateErrorText[16];
extern char gGpiDisconnectedError[48];
extern char gGpNoCallbackError[16];
extern char gGpInvalidStatusError[16];
extern char gGpInvalidIndexError[16];
extern char gGpBuddyStatusAssertText[12];
extern char gGpFileName[8];
extern char gGpi_SessKeyKey[12];    /* \sesskey\ */
extern char gGpFinalTag[8];    /* \final\ */
extern char gGpInvalidReasonError[16];
extern char gGpAddBuddyCommand[12];    /* \addbuddy\ */
extern char gGpNewProfileIdKey[16];    /* \newprofileid\ */
extern char gGpiReasonKey[12];    /* \reason\ */
extern char gGpInvalidMessageError[20];
extern char gGpInvalidStatusStringError[24];
extern char gGpInvalidLocationError[24];
extern char gGpiStatusKey[12];    /* \status\ */
extern char gGpStatStringKey[16];    /* \statstring\ */
extern char gGpLocationStringKey[12];    /* \locstring\ */

#endif /* GAME_PROFILE_TEXT_H_ */
