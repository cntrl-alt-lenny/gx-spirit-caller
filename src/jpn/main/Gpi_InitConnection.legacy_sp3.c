#include <runtime/string.h>
#include "../game/buddy_service.h"

extern void Gs_DoNothing(void);
extern int Gs_GetMilliseconds(void);
extern void Runtime_SetRandomSeed(unsigned int seed);
extern char gGpiInitializeDebugText[];

/* Creates the object; Gpi_StartConnection connects it. `out` stays null if this fails. */
int Gpi_InitConnection(GpConnection **out, int productId, int namespaceId) {
    GpConnection *c;
    int i;
    int result;

    *out = 0;
    c = (GpConnection *)GsMem_Alloc(sizeof(GpConnection));
    if (c == 0) {
        return GP_OUT_OF_MEMORY;
    }
    memset(c, 0, sizeof(GpConnection));
    c->errorMessage[0] = 0;
    c->errorCode = 0;
    c->keepProfiles = 1;
    c->keepBuddies = 0;
    c->isIdle = 0;
    c->firewall = 0;
    c->productId = productId;
    c->namespaceId = namespaceId;
    if (Gpi_InitProfileTable(&c) == 0) {
        GsMem_Free(c);
        c = 0;
        return GP_OUT_OF_MEMORY;
    }
    c->unk420 = 0;
    for (i = 0; i < GP_CALLBACK_COUNT; i++) {
        c->callbacks[i].function = 0;
        c->callbacks[i].user = 0;
    }
    c->unk460 = 0;
    Gpi_IgnoreDebugMessage((int)&c, gGpiInitializeDebugText);
    result = Gpi_ResetConnection(&c);
    if (result != 0) {
        Gpi_FreeConnection(&c);
        return result;
    }
    Gs_DoNothing();
    Runtime_SetRandomSeed(Gs_GetMilliseconds());
    *out = c;
    return GP_NO_ERROR;
}
