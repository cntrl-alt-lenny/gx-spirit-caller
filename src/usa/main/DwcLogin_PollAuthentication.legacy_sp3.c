/* DwcLogin_PollAuthentication: see how the authentication goes. When it is done, log in to the
 * presence server. After an error start it again, unless more than 10 seconds have passed since
 * DwcLogin_StartAuthentication: then the login fails. */
#include "../game/dwc_session.h"
#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <runtime/string.h>

enum { RETRY_MILLISECONDS = 10000 };

extern int gDwcLoginCallbackArg;                   /* argument of gDwcLoginAuthCallback */
extern DwcAuthCallback gDwcLoginAuthCallback;       /* goes on after the authentication */

extern void DwcAuth_CopyResult(DwcAuthResult *out);    /* the type of dwc_http.h, again */
extern int DwcAuth_GetStatus(void);
extern void DwcAuth_FreeResources(void);
extern int DwcAuth_StartRequest(DwcAuthConfig *config, struct DwcHttp *http);
extern int Dwc_CountWideChars(unsigned short *text);
extern void DwcLogin_ConnectToPresence(char *authToken, char *challenge, GpLoginCallback callback,
                                       int newState);
extern void DwcLogin_HandleGpConnect(GpConnection **gp, GpLoginReply *reply, void *arg);
extern void DwcLogin_FailLogin(int error, int detail);
extern int DWCi_Acc_IsAuthentic(const void *userData);

void DwcLogin_PollAuthentication(void) {
    DwcAuthResult result;
    DwcAuthResult failure;
    DwcAuthConfig config;

    if (DwcAuth_GetStatus() == DWC_AUTH_DONE) {
        DwcAuth_CopyResult(&result);
        strcpy(gDwcLogin->authToken, result.token);
        strcpy(gDwcLogin->challenge, result.challenge);
        DwcAuth_FreeResources();
        Dwc_FreeMemory(0, gDwcLogin->authWork, 0);
        gDwcLogin->authWork = 0;
        if (DWCi_Acc_IsAuthentic(gDwcLogin->userData)) {
            gDwcLoginAuthCallback(gDwcLogin->authToken, gDwcLogin->challenge, gDwcLoginCallbackArg);
        } else {
            DwcLogin_ConnectToPresence(gDwcLogin->authToken, gDwcLogin->challenge,
                                       DwcLogin_HandleGpConnect, DWC_LOGIN_FIRST_CONNECTING);
        }
    } else {
        if (DwcAuth_GetStatus() == DWC_AUTH_RUNNING) {
            return;
        }
        if (DWC_TICKS_TO_MS(OS_GetTick() - gDwcLogin->authTick) > RETRY_MILLISECONDS) {
            DwcAuth_CopyResult(&failure);
            DwcAuth_FreeResources();
            Dwc_FreeMemory(0, gDwcLogin->authWork, 0);
            gDwcLogin->authWork = 0;
            DwcLogin_FailLogin(DWC_ERROR_LOGIN, failure.code);
        } else {
            DwcAuth_FreeResources();
            MI_CpuFill8(&config, 0, sizeof(config));
            MI_CpuCopyBytes(gDwcLogin->playerName, config.playerName,
                          (Dwc_CountWideChars(gDwcLogin->playerName) << 1) + 2);
            strcpy(config.userName, &gDwcLogin->userName[DWC_USER_ID_LENGTH]);
            config.alloc = Dwc_AllocateMemory;
            config.free = Dwc_FreeMemory;
            DwcAuth_StartRequest(&config, gDwcLogin->authWork);
        }
    }
}
