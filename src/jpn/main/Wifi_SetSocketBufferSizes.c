#include "../game/wifi_session.h"

void Wifi_SetSocketBufferSizes(WifiSession *session, int sendBufferSize, int receiveBufferSize) {
    session->sendBufferSize = sendBufferSize;
    session->receiveBufferSize = receiveBufferSize;
}
