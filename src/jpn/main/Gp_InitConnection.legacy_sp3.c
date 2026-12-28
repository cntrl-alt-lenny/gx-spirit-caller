#include "../game/buddy_service.h"

extern int gGsServiceStatus;

int Gp_InitConnection(GpConnection **out, int productId, int namespaceId) {
    if (gGsServiceStatus != 1) return GP_INVALID_CALL;
    if (out == 0) return GP_INVALID_CALL;
    return Gpi_InitConnection(out, productId, namespaceId);
}
