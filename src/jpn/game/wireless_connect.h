#ifndef GAME_WIRELESS_CONNECT_H_
#define GAME_WIRELESS_CONNECT_H_

struct WcmBssDesc;
struct WepOptions;
extern int WCM_CleanupAsync(void);
extern int WCM_ConnectAsync(struct WcmBssDesc *bssDesc, struct WepOptions *wep, unsigned int flags);
extern int WCM_DisconnectAsync(void);
extern int WCM_Finish(void);
extern int WCM_Init(void *buffer, unsigned int size);
extern int WCM_SearchAsync(const unsigned char *bssid, const unsigned char *ssid, unsigned int options);

#endif /* GAME_WIRELESS_CONNECT_H_ */
