/* SpriteSet_Free: invoke `tasks1[0..p->count-1]`, re-reading
 * p->count each iter (mwcc 2.0/sp1p5 can't prove the call
 * doesn't aliase *p), then invoke `tasks2[0..1]`. Style B
 * epilogue.
 */

extern void Task_InvokeLocked(void *p);

typedef struct {
    unsigned short count;
} state_0201ef3c_t;

void SpriteSet_Free(state_0201ef3c_t *p, void **tasks1, void **tasks2) {
    int i;
    for (i = 0; i < p->count; i++) {
        Task_InvokeLocked(tasks1[i]);
    }
    for (i = 0; i < 2; i++) {
        Task_InvokeLocked(tasks2[i]);
    }
}
