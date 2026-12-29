#include "../game/socket_service.h"
#include "../game/sockets.h"

void SOCLi_AddSocketToList(Socket **head, Socket *new_node) {
    new_node->next = *head;
    *head = new_node;
}
