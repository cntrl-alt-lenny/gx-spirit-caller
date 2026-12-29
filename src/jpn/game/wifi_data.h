#ifndef GAME_WIFI_DATA_H_
#define GAME_WIFI_DATA_H_

extern int gWifiExchangeStarted;
extern int gLinkKind;
extern int gWifiUserInfoStatus;    /* below 0: the saved settings are not read yet */
extern char gWifiGameName[12];    /* the game name */
extern char gWifiGameSecretKey[8];    /* the secret key */

#endif /* GAME_WIFI_DATA_H_ */
