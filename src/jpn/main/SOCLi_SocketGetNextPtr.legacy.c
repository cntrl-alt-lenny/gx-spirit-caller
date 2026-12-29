#include "../game/socket_service.h"
#include "../game/sockets.h"

Socket **SOCLi_SocketGetNextPtr(Socket **head, Socket *target) {
    Socket *cur = *head;
    Socket **link = head;

    while (cur != 0) {
        if (cur == target) {
            return link;
        }
        link = &cur->next;
        cur = cur->next;
    }
    return 0;
}
