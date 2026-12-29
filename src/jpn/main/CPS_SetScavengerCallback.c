#include "../game/cps_link.h"

void CPS_SetScavengerCallback(void *p) {
    gCpsScavengerCallback = (void (*)(void))p;
}
