/* Gs_IsSocketReadable: out-param sibling of Gs_IsSocketWritable (out is the 2nd arg). legacy_sp3
 * tier (1.2/sp4). */
#include "../game/gs_sockets.h"
#include "../game/server_browser.h"

int Gs_IsSocketReadable(int sock) {
    int readable = 0;
    if (Gs_PollSocket(sock, &readable, 0, 0) == 1) {
        return readable;
    }
    return 0;
}
