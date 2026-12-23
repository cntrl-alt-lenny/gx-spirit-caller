/* func_020953e0: IRQ-bracketed linked-list traversal counter.
 * Counts the number of `next` pointer hops from `data_021a6674`
 * to a NULL terminator. Returns 0 if the head pointer is NULL.
 *
 * Style A epilogue → routed via .legacy.c (mwcc 1.2/sp2p3).
 */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

typedef struct list_node {
    struct list_node *next;
} list_node_t;

extern list_node_t *data_021a6674;

int func_020953e0(void) {
    int saved = OS_DisableIrq();
    int count = 0;
    list_node_t *p = data_021a6674;
    while (p != 0) {
        p = p->next;
        count++;
    }
    OS_RestoreIrq(saved);
    return count;
}
