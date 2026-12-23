/* func_ov000_021aad90: linked-list traversal — invoke Task_InvokeLocked
 * on each node's handle at +0xc.
 *
 * Interesting order: the next-pointer is loaded BEFORE the invoke,
 * so the handle can free/relocate the current node without disrupting
 * traversal. Classic queue-drain pattern.
 */

extern void Task_InvokeLocked(void *p);

typedef struct node {
    char         _pad_00[0xc];
    struct node *next;
} ov000_node_t;

extern ov000_node_t *data_ov000_021c744c;

void func_ov000_021aad90(void) {
    ov000_node_t *p = data_ov000_021c744c;
    while (p != 0) {
        ov000_node_t *next = p->next;
        Task_InvokeLocked(p);
        p = next;
    }
}
