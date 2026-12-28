/* SOCLi_AddOpenSocket: thunk — `SOCLi_AddSocketToList(gSoclSocketList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclSocketList
 *     bx ip
 */

struct Socket;
extern void SOCLi_AddSocketToList(struct Socket **head, struct Socket *new_node);
extern struct Socket *gSoclSocketList;

void SOCLi_AddOpenSocket(struct Socket *socket) {
    SOCLi_AddSocketToList(&gSoclSocketList, socket);
}
