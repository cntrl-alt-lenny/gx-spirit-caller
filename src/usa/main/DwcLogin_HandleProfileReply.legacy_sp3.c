/* DwcLogin_HandleProfileReply: during the first login, this player's profile came from the presence
 * server. If it bears no user name yet, write ours to it and read it back until it is there; then
 * the login ID is ours for good and the login starts again with it. If the profile already bears a
 * name, the login ID belongs to somebody else: try another one. */
#include "../game/dwc_session.h"
#include <runtime/string_compare.h>

extern int gDwcLoginCallbackArg;                   /* argument of gDwcLoginAuthCallback */
extern DwcAuthCallback gDwcLoginAuthCallback;       /* goes on after the authentication */

extern void DWCi_Acc_LoginIdToUserName(void *loginId, unsigned int gameCode, char *userName);
extern void DWCi_Acc_SetLoginIdToUserData(DwcUserData *userData, DwcRecord *loginId,
                                          int profileId);
extern int Gp_SetProfileField(GpConnection **gp, int field, char *value);
extern void Gp_Disconnect(char *gp);
extern int DwcLogin_CheckGpResult(int result);
extern void DwcLogin_StartAuthentication(DwcAuthCallback callback, int arg);
extern void DwcLogin_StartPresenceLogin(char *authToken, char *challenge, int unused);

void DwcLogin_HandleProfileReply(GpConnection **gp, GpProfileReply *profile, void *arg) {
    char newName[DWC_USER_NAME_SIZE];
    char wantedName[DWC_USER_NAME_SIZE];
    char finalName[DWC_USER_NAME_SIZE];     /* made, but not used */
    DwcLoginWork *login;

    if (profile->result != 0) {
        return;
    }
    if (gDwcLogin->state == DWC_LOGIN_FIRST_CONNECTING) {
        if (profile->lastName[0] == 0) {
            DWCi_Acc_LoginIdToUserName(&gDwcLogin->userData->tempLoginId, gDwcLogin->gameCode,
                                       newName);
            if (DwcLogin_CheckGpResult(Gp_SetProfileField(gp, GP_FIELD_LAST_NAME, newName))) {
                return;
            }
            gDwcLogin->state = DWC_LOGIN_NAMING_PROFILE;
            if (DwcLogin_CheckGpResult(Gp_RequestProfile(gp, profile->profileId, 0, 0,
                                                         DwcLogin_HandleProfileReply, 0))) {
                return;
            }
        } else {
            Gp_Disconnect((char *)gp);
            DwcLogin_StartAuthentication(DwcLogin_StartPresenceLogin, 0);
            gDwcLogin->state = DWC_LOGIN_AUTHENTICATING;
        }
    } else if (gDwcLogin->state == DWC_LOGIN_NAMING_PROFILE) {
        DWCi_Acc_LoginIdToUserName(&gDwcLogin->userData->tempLoginId, gDwcLogin->gameCode,
                                   wantedName);
        if (strcmp((unsigned char *)profile->lastName, (unsigned char *)wantedName) == 0) {
            DWCi_Acc_LoginIdToUserName(&gDwcLogin->tempLoginId, gDwcLogin->gameCode, finalName);
            DWCi_Acc_SetLoginIdToUserData(gDwcLogin->userData, &gDwcLogin->tempLoginId,
                                          profile->profileId);
            Gp_Disconnect((char *)gp);
            login = gDwcLogin;
            gDwcLoginAuthCallback(login->authToken, login->challenge, gDwcLoginCallbackArg);
        } else {
            if (DwcLogin_CheckGpResult(Gp_RequestProfile(gp, profile->profileId, 0, 0,
                                                         DwcLogin_HandleProfileReply, 0))) {
                return;
            }
        }
    }
}
