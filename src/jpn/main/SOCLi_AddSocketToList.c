/* SOCLi_AddSocketToList: linked-list insert at head — `new->next = *head;
 * *head = new;`. Variant of PMi_PrependList with the next
 * pointer at offset 0x7c instead of 0x8, and no null-check on the
 * head pointer.
 *
 *     ldr r2, [r0, #0x0]
 *     str r2, [r1, #0x7c]
 *     str r1, [r0, #0x0]
 *     bx  lr
 */

#include "../game/sockets.h"

void SOCLi_AddSocketToList(Socket **head, Socket *new_node) {
    new_node->next = *head;
    *head = new_node;
}
