#include "../game/buddy_profiles.h"
#include "../game/network_text.h"

#include "../game/buddy_service.h"
int Gp_SetCallback(GpConnection **pp, int index, GpCallbackFunction callback, void *user) {
    GpConnection *p;
    if (pp == 0 || (p = *pp) == 0) {
        return 2;
    }
    if (index < 0 || index >= 6) {
        Gpi_SetErrorString(pp, gGpInvalidFunctionError);
        return 2;
    }
    p->callbacks[index].function = callback;
    p->callbacks[index].user = user;
    return 0;
}
