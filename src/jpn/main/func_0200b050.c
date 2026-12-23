/* func_0200b050: invoke each non-null entry in p->tasks[0..n-1],
 * then invoke p->tasks itself and p. Returns 1 on success, 0 if
 * p was null. Style B (1-step pop into pc). The asm has TWO
 * separate `pop` instructions — the early-zero return path is
 * a distinct epilogue, not a shared one.
 *
 * To force separate pops, the early-zero return goes at the very end of the function with the main
 * flow finishing first.
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    int    count;
    void **tasks;
} task_list_06c_t;

int func_0200b050(task_list_06c_t *p) {
    int i;
    int n;
    if (p != 0) {
        n = p->count;
        for (i = 0; i < n; i++) {
            void *t = p->tasks[i];
            if (t != 0) Task_InvokeLocked(t);
        }
        Task_InvokeLocked(p->tasks);
        Task_InvokeLocked(p);
        return 1;
    }
    return 0;
}
