/* DwcLogin_StartAuthentication: ask the authentication server to let this player in; callback goes
 * on from there. A player without a login ID of the server gets a temporary one. If there is a
 * valid one from an earlier call, it gets another random player ID. */
#include "../game/dwc_login_state.h"
#include "../game/dwc_account.h"
#include "../game/dwc_session.h"
#include <nitro/mi.h>
#include <nitro/os_time.h>
#include <runtime/string.h>

extern void DwcLogin_StartAuthentication(DwcAuthCallback callback, int arg);
extern int Dwc_CountWideChars(unsigned short *arr);
extern void *Dwc_AllocMemory(int allocationKind, int size, int alignment);

enum { AUTH_WORK_SIZE = 0x1c10 };

/* One step of a random number generator, with the time as its start. */
#define RANDOM_FACTOR 0x5d588b656c078965ULL
#define RANDOM_ADDEND 0x269ec3ULL

extern int DwcAuth_StartRequest(DwcAuthConfig *config, struct DwcHttp *http);

void DwcLogin_StartAuthentication(DwcAuthCallback callback, int arg) {
    DwcAuthConfig config;
    struct DwcHttp *work;

    MI_CpuFill8(&config, 0, sizeof(config));
    gDwcLoginAuthCallback = callback;
    gDwcLoginCallbackArg = arg;
    if (DWCi_Acc_IsAuthentic(gDwcLogin->userData)) {
        DWCi_Acc_LoginIdToUserName(&gDwcLogin->userData->loginId, gDwcLogin->userData->gameCode,
                                   gDwcLogin->userName);
    } else {
        if (!DWCi_Acc_IsValidLoginId(&gDwcLogin->tempLoginId)) {
            if (DWCi_Acc_CheckConsoleUserId(&gDwcLogin->userData->tempLoginId)) {
                gDwcLogin->tempLoginId = gDwcLogin->userData->tempLoginId;
            } else {
                DWCi_Acc_CreateTempLoginId(&gDwcLogin->tempLoginId);
            }
        } else {
            DWCi_Acc_SetPlayerId(&gDwcLogin->tempLoginId,
                                 (int)((OS_GetTick() * RANDOM_FACTOR + RANDOM_ADDEND) >> 32));
        }
        DWCi_Acc_LoginIdToUserName(&gDwcLogin->tempLoginId, gDwcLogin->gameCode,
                                   gDwcLogin->userName);
    }
    MI_CpuCopyBytes(gDwcLogin->playerName, config.playerName,
                  (Dwc_CountWideChars(gDwcLogin->playerName) << 1) + 2);
    strcpy(config.userName, &gDwcLogin->userName[DWC_USER_ID_LENGTH]);
    config.alloc = Dwc_AllocateMemory;
    config.free = Dwc_FreeMemory;
    work = Dwc_AllocMemory(0, AUTH_WORK_SIZE, 4);
    gDwcLogin->authWork = work;
    gDwcLogin->authTick = OS_GetTick();
    DwcAuth_StartRequest(&config, work);
}
