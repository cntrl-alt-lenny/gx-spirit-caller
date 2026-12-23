/* PMi_ExecuteList: linked-list walk with per-node fn(data) (sp2p3). */

typedef void (*fn_0209a854_t)(void *data);

typedef struct node_0209a854 {
    fn_0209a854_t              fn;          /* +0x0 */
    void                      *data;        /* +0x4 */
    struct node_0209a854      *next;        /* +0x8 */
} node_0209a854_t;

void PMi_ExecuteList(node_0209a854_t *n) {
    if (n == 0) return;
    do {
        n->fn(n->data);
        n = n->next;
    } while (n != 0);
}
