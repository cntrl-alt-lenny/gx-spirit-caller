/* func_020322e8: walk a list; for each node, if (node->f10 & 2) and
 * node->f14==0, call func_02031f70(node, 2) then func_02031ebc(head, node).
 * head=r0(r7); first node = head->f8; next = node->f4; stop when next==0.
 * Early-out if head==0 or head->f8==0.
 */

extern void func_02031f70(void *node, int k);
extern void func_02031ebc(void *head, void *node);

struct LNode_020322e8 {
    char                  _pad0[0x4];
    struct LNode_020322e8 *f4;   /* +0x4 next */
    struct LNode_020322e8 *f8;   /* +0x8 */
    char                  _pad1[0x4];
    int                   f10;   /* +0x10 */
    int                   f14;   /* +0x14 */
};

void func_020322e8(struct LNode_020322e8 *head) {
    struct LNode_020322e8 *node;
    if (head == 0) return;
    node = head->f8;
    if (node == 0) return;
    do {
        struct LNode_020322e8 *next = node->f4;
        if ((node->f10 & 2) && node->f14 == 0) {
            func_02031f70(node, 2);
            func_02031ebc(head, node);
        }
        node = next;
    } while (node != 0);
}
