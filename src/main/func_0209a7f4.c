/* func_0209a7f4: thunk — `PMi_DeleteList(data_021a83e0, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a83e0
 *     bx ip
 */

struct node;
extern void PMi_DeleteList(struct node **head, struct node *node);
extern struct node *data_021a83e0;

void func_0209a7f4(struct node *arg) {
    PMi_DeleteList(&data_021a83e0, arg);
}
