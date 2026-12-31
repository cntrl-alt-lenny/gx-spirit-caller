#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

void Gp_DestroyConnection(GpConnection **pp) {
    if (pp == 0) {
        return;
    }
    if (*pp == 0) {
        return;
    }
    Gpi_FreeConnection(pp);
}
