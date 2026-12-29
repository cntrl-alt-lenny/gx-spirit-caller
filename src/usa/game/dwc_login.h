#ifndef GAME_DWC_LOGIN_H_
#define GAME_DWC_LOGIN_H_

#include "../game/buddy_service.h"

/* Start authentication and complete the login to the presence service. */

extern int DwcLogin_CheckGpResult(int param);
extern void DwcLogin_ClearFields04And30(void);
extern void DwcLogin_ConnectToPresence(char *authToken, char *challenge, GpLoginCallback callback,
    int newState);
extern void DwcLogin_FailLogin(int error, int detail);
extern void *DwcLogin_GetUserData(void);
extern void DwcLogin_HandleGpConnect(GpConnection **gp, GpLoginReply *reply, void *arg);
extern void DwcLogin_HandleProfileReply(GpConnection **gp, GpProfileReply *profile, void *arg);
extern int DwcLogin_IsLoggedIn(void);
extern void DwcLogin_PollAuthentication(void);
extern void DwcLogin_ReleaseWork(void);
extern void DwcLogin_StartLogin(void);
extern void DwcLogin_StartPresenceLogin(char *authToken, char *challenge, int unused);
extern void DwcLogin_UpdateLogin(void);

#endif /* GAME_DWC_LOGIN_H_ */
