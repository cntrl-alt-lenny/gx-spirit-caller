/* Gs_CloseSocket: twin of Gs_SendBuffer with SOC_CloseSocket as
 * source. sp3.
 */

#include "../game/buddy_service.h"
#include "../game/gs_sockets.h"

int Gs_CloseSocket(int socket) {
    return Gs_CheckSocketResult(SOC_CloseSocket(socket), -1);
}
