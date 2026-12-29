/* Wifi_ClosePlayerConnection: drop arg 0, pass arg 1 as new arg 0 (`mov r0, r1`).
 *
 *     ldr ip, =Dwc_ClosePlayerConnection
 *     mov r0, r1
 *     bx ip
 */
#include "../game/dwc_connections.h"
#include "../game/wifi_link.h"

int Wifi_ClosePlayerConnection(int unused, int b) {
    return Dwc_ClosePlayerConnection(b);
}
