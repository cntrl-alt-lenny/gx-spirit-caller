#include <runtime/string.h>
#include "../game/buddy_service.h"

extern void Gs_DoNothing(void);
extern int Gs_GetMilliseconds(void);
extern void Runtime_SetRandomSeed(unsigned int seed);
extern char gGpiInitializeDebugText[];

/* Creates the object; Gpi_StartConnection connects it. `out` stays null if this fails. */
int Gpi_InitConnection(GpConnection **out, int productId, int namespaceId) {
    GpConnection *client;
    int i;
    int result;

    *out = 0;
    client = (GpConnection *)GsMem_Alloc(sizeof(GpConnection));
    if (client == 0) {
        return GP_OUT_OF_MEMORY;
    }
    memset(client, 0, sizeof(GpConnection));
    client->errorMessage[0] = 0;
    client->errorCode = 0;
    client->keepProfiles = 1;
    client->keepBuddies = 0;
    client->isIdle = 0;
    client->firewall = 0;
    client->productId = productId;
    client->namespaceId = namespaceId;
    if (Gpi_InitProfileTable(&client) == 0) {
        GsMem_Free(client);
        client = 0;
        return GP_OUT_OF_MEMORY;
    }
    client->unk420 = 0;
    for (i = 0; i < GP_CALLBACK_COUNT; i++) {
        client->callbacks[i].function = 0;
        client->callbacks[i].user = 0;
    }
    client->unk460 = 0;
    Gpi_IgnoreDebugMessage((int)&client, gGpiInitializeDebugText);
    result = Gpi_ResetConnection(&client);
    if (result != 0) {
        Gpi_FreeConnection(&client);
        return result;
    }
    Gs_DoNothing();
    Runtime_SetRandomSeed(Gs_GetMilliseconds());
    *out = client;
    return GP_NO_ERROR;
}
