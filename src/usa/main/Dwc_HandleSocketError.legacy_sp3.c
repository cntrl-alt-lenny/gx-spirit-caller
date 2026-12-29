#include "../game/dwc_service_data.h"
#include "../game/dwc_connections.h"
#include "../game/gs_sockets.h"
#include "../game/peer_socket.h"
#include "../game/dwc_session.h"
#include "../game/datagrams.h"

/* A Gt2SocketErrorCallback: the socket for the other consoles has failed. The caller frees it after
 * this. */
void Dwc_HandleSocketError(Gt2Socket *socket) {
    gDwcLastSocketError = Gs_GetSocketError(Gt2_GetSocketHandle(socket));
    Dwc_SetError(9, 0xfffe8515);
    gDwcControl->socket = 0;
}
