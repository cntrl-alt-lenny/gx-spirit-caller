/* func_0209a80c: thunk — `PMi_DeleteList(data_021a83d8, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a83d8
 *     bx ip
 */

struct node;
extern void PMi_DeleteList(struct node **head, struct node *node);
extern struct node *data_021a83d8;

void func_0209a80c(struct node *arg) {
    PMi_DeleteList(&data_021a83d8, arg);
}
