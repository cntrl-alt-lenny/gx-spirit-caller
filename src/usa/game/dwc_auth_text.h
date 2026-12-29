#ifndef GAME_DWC_AUTH_TEXT_H_
#define GAME_DWC_AUTH_TEXT_H_

extern char gDwcAuthSdkVersionFormat[12];    /* "%03d%03d" */
extern char gDwcAuthSdkVersionKey[8];    /* "sdkver" */
extern char gDwcAuthUserIdKey[8];    /* "userid" */
extern char gDwcAuthPasswdKey[8];    /* "passwd" */
extern char gDwcAuthBssidKey[8];    /* "bssid" */
extern char gDwcAuthApInfoKey[8];    /* "apinfo" */
extern char gDwcAuthGameCodeKey[8];    /* "gamecd" */
extern char gDwcAuthMakerCodeKey[8];    /* "makercd" */
extern char gDwcAuthUnitCodeKey[8];    /* "unitcd" */
extern char gDwcAuthMacAddressFieldName[8];    /* "macadr" */
extern char gDwcAuthLangKey[8];    /* "lang" */
extern char gDwcAuthBirthKey[8];    /* "birth" */
extern char gDwcAuthDevTimeKey[8];    /* "devtime" */
extern char gDwcAuthDevNameKey[8];    /* "devname" */
extern char gDwcAuthSsidFieldName[8];    /* "ssid" */
extern char gDwcAuthUserAgentFormat[24];    /* "Nitro WiFi SDK/%d.%d" */
extern char gDwcAuthUserAgentHeader[12];    /* "User-Agent" */
extern char gDwcAuthGameCodeHeader[16];    /* "HTTP_X_GAMECD" */
extern int gDwcAuthSendIsWfc;    /* 1 would add the field "iswfc" */
extern char gDwcAuthAcctCreateAction[12];
extern char gDwcAuthActionKey[8];
extern char gDwcAuthLoginAction[8];
extern char gDwcAuthGsbrcdKey[8];
extern char gDwcAuthIsWfcValue[4];
extern char gDwcAuthIsWfcKey[8];
extern char gDwcAuthIngameNameKey[12];
extern char gDwcAuthUserIdFormat[8];    /* "%013llu" */
extern char gDwcAuthPasswordFormat[8];    /* "%03u" */
extern char gDwcAuthHexByteFormat[8];    /* "%02x" for the language and each MAC address byte */
extern char gDwcAuthBirthdayFormat[12];    /* "%02x%02x" */
extern char gDwcAuthDeviceTimeFormat[28];    /* "%02d" six times: year to second */
extern char gDwcAuthApInfoFormat[16];    /* "%02d:0000000-00" */
extern char gDwcAuthFreeWorkTag[16];    /* "FREE DWCauth" */
extern int gDwcAuthResult;
extern char gDwcAuthDateHeader[8];
extern char gDwcAuthHttpResultKey[12];
extern char gDwcAuthReturnCodeKey[12];
extern char gDwcAuthTokenKey[8];
extern char gDwcAuthLocatorKey[8];
extern char gDwcAuthChallengeFieldName[12];
extern char gDwcAuth_DateTimeKey[12];
extern char gDwcAuthCookieHeader[12];
extern char gDwcAuthWorkAllocName[16];    /* the names given to alloc */
extern char gDwcAuthWorkFreeName[12];    /* and free */
extern char gDwcAuthReleaseUrl[32];    /* "https://nas.nintendowifi.net/ac" */
extern char gDwcAuthSampleHttpDate[32];
extern long long gDwcAuthServerTimeOffset;
extern int gDwcAuthHasServerTimeOffset;
extern char gDwcAuthAllocWorkTag[16];    /* "ALLOC DWCauth" */
extern char gDwcAuthTestUrl[40];

#endif /* GAME_DWC_AUTH_TEXT_H_ */
