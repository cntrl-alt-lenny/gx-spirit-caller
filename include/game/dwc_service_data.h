#ifndef GAME_DWC_SERVICE_DATA_H_
#define GAME_DWC_SERVICE_DATA_H_

extern char gDwcApShapMarker[12];
extern char gDwcApUsbAccessPointName[12];
extern const int gDwcApSearchChannelMasks[13];    /* one option word per channel number */
extern char gDwcStatusMaxPlayersKey[4];    /* "SCM" */
extern char gDwcFriendsPlayerCountKey[4];    /* "SCN" */
extern char gDwcUserNameFormat[16];
extern char gDwcAccBase32Digits[36];
extern char gDwcStatusMdfKey[4];    /* "MDF": only has to be there */
extern int gDwcErrorKind;
extern int gDwcErrorCode;
extern char gDwcOnlineEmptyStatusText[4];    /* an empty text */
extern char gDwcDelimitedPairFormat[12];
extern char gDwcFriendKeyFormat[8];
extern char gDwcBuddyMessageTag[8];    /* "GPCM" */
extern int gDwcLastSocketError;
extern char gDwcGameName[256];    /* the game name */
extern char gDwcSecretKey[256];    /* the secret key */
extern char gDwcJoinFriendMaxPlayersKey[4];    /* "SCM": how many players the host wants */
extern char gDwcApSocketSettingsDefaultText[12];    /* "NINTENDO-DS" */

#endif /* GAME_DWC_SERVICE_DATA_H_ */
