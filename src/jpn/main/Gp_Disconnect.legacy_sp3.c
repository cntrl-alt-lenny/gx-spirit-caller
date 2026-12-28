/* Gp_Disconnect: bails out if obj is null, obj's field_0 pointer is
 * null, or field_0->field_0x108 is nonzero. Otherwise notifies
 * Gpi_Disconnect(obj, 1) then Gpi_ResetConnection(obj).
 */
#include "../game/buddy_service.h"

extern void Gpi_Disconnect(GpConnection **connection, int sendLogout);
extern int Gpi_ResetConnection(GpConnection **connection);

void Gp_Disconnect(GpConnection **obj) {
    GpConnection *inner;

    if (obj == 0) return;

    inner = *obj;
    if (inner == 0) return;

    if (inner->isIdle != 0) return;

    Gpi_Disconnect(obj, 1);
    Gpi_ResetConnection(obj);
}
