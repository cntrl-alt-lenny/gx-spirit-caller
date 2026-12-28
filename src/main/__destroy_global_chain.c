typedef void (*fn_020b42b0_t)(void *arg, int neg1);
typedef struct node_020b42b0 {
    struct node_020b42b0 *next; /* +0x0 */
    fn_020b42b0_t fn; /* +0x4 */
    void *arg; /* +0x8 */
} node_020b42b0_t;

extern node_020b42b0_t *gGlobalDestructorChain;

void __destroy_global_chain(void) {
    node_020b42b0_t *n = gGlobalDestructorChain;

    if (n == 0) {
        return;
    }
    do {
        gGlobalDestructorChain = n->next;
        n->fn(n->arg, -1);
        n = gGlobalDestructorChain;
    } while (n != 0);
}
