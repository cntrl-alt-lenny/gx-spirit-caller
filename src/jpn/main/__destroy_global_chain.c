/* __destroy_global_chain: linked-list-walk-with-pop until empty (sp1p5 default). */

typedef void (*fn_020b42b0_t)(void *arg, int neg1);

typedef struct node_020b42b0 {
    struct node_020b42b0   *next;        /* +0x0 */
    fn_020b42b0_t           fn;          /* +0x4 */
    void                   *arg;         /* +0x8 */
} node_020b42b0_t;

extern node_020b42b0_t *data_021aa3a0;

void __destroy_global_chain(void) {
    node_020b42b0_t *n = data_021aa3a0;
    if (n == 0) return;
    do {
        data_021aa3a0 = n->next;
        n->fn(n->arg, -1);
        n = data_021aa3a0;
    } while (n != 0);
}
