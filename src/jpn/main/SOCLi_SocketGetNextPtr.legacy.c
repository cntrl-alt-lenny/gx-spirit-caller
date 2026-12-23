/* SOCLi_SocketGetNextPtr: find a node in a linked list, return &(the link to it).
 *
 *     ldr r2, [r0]
 *     cmp r2, #0x0
 *     beq .L_24
 * .L_c:
 *     cmp r2, r1
 *     bxeq lr
 *     add r0, r2, #0x7c
 *     ldr r2, [r2, #0x7c]
 *     cmp r2, #0x0
 *     bne .L_c
 * .L_24:
 *     mov r0, #0x0
 *     bx lr
 */

struct s_0206e504_node {
    char _pad_00[0x7c];
    struct s_0206e504_node *next;
};

void *SOCLi_SocketGetNextPtr(struct s_0206e504_node **self, struct s_0206e504_node *target) {
    struct s_0206e504_node *cur = *self;
    void *link = self;

    if (cur == 0) {
        goto notfound;
    }
    while (1) {
        if (cur == target) {
            return link;
        }
        link = &cur->next;
        cur = cur->next;
        if (cur == 0) {
            goto notfound;
        }
    }

notfound:
    return 0;
}
