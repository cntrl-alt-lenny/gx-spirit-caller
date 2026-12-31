#include "../game/buddy_profiles.h"
#include "../game/server_browser.h"
#include "../game/buddy_service.h"

int Gp_InitConnection(GpConnection **out, int productId, int namespaceId) {
    if (gGsServiceStatus != 1) {
        return GP_INVALID_CALL;
    }
    if (out == 0) {
        return GP_INVALID_CALL;
    }
    return Gpi_InitConnection(out, productId, namespaceId);
}
