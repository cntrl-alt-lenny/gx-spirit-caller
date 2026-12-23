/* func_02095744: IRQ-bracketed linked-list "append node" — if
 * the tail (data_021a6678) is null, point head AND tail at the
 * new node; otherwise chain the new node onto the current tail
 * and update tail. Always: arg->next = NULL.
 */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

typedef struct list_node_3 {
    struct list_node_3 *next;
} list_node_3_t;

extern list_node_3_t *data_021a6674;  /* head */
extern list_node_3_t *data_021a6678;  /* tail */

void func_02095744(list_node_3_t *arg) {
    int saved = OS_DisableIrq();
    if (data_021a6678 == 0) {
        data_021a6678 = arg;
        data_021a6674 = arg;
    } else {
        data_021a6678->next = arg;
        data_021a6678 = arg;
    }
    arg->next = 0;
    OS_RestoreIrq(saved);
}
