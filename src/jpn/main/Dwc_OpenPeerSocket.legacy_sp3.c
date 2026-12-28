/* Dwc_OpenPeerSocket: open the socket for the connections to other consoles, at a random port, if
 * it is not open yet. Return 0 or the error. */
#include "../game/dwc_session.h"
#include "../game/datagrams.h"

enum { FIRST_PORT = 0xc000, PORT_COUNT = 0x4000 };

extern unsigned int Dwc_GetRandomValue(unsigned int limit);
extern char *Gt2_FormatEndpoint(unsigned int address, int port, char *text);
extern int Dwc_CheckPeerSocketResult(int result);
extern void Dwc_HandleSocketError(Gt2Socket *socket);
extern void DwcMatch_HandleIncomingConnection(Gt2Socket *socket, Gt2Connection *connection,
                                              int address, int port, int latency, void *message,
                                              int size);
extern int DwcMatch_RouteUdpDatagram(Gt2Socket *socket, int address, int port, void *data,
                                     int length);

int Dwc_OpenPeerSocket(void) {
    DwcSession *session;
    int offset;
    int port;
    char *endpoint;
    int result;

    if (gDwcControl->socket != 0) {
        return 0;
    }

    offset = Dwc_GetRandomValue(PORT_COUNT);
    port = (unsigned short)(offset + FIRST_PORT);
    session = gDwcControl;
    endpoint = Gt2_FormatEndpoint(0, port, 0);
    result = Gt2_OpenSocket((Gt2Socket **)&gDwcControl->socket, endpoint, session->sendBufferSize,
                            session->receiveBufferSize, Dwc_HandleSocketError);

    if (Dwc_CheckPeerSocketResult(result) != 0) {
        return result;
    }

    Gt2_SetConnectionListener(gDwcControl->socket, DwcMatch_HandleIncomingConnection);
    Gt2_SetUnknownPeerCallback(gDwcControl->socket, DwcMatch_RouteUdpDatagram);
    return result;
}
