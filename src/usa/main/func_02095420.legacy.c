/* func_02095420: identical shape to func_020953e0 — IRQ-bracketed
 * linked-list traversal counter, different head pointer.
 */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

typedef struct list_node_2 {
    struct list_node_2 *next;
} list_node_2_t;

extern list_node_2_t *data_021a666c;

int func_02095420(void) {
    int saved = OS_DisableIrq();
    int count = 0;
    list_node_2_t *p = data_021a666c;
    while (p != 0) {
        p = p->next;
        count++;
    }
    OS_RestoreIrq(saved);
    return count;
}
