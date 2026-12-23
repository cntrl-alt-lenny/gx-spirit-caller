/* func_0204537c: 4-arg tail-call thunk into func_02045420.
 * Sibling of func_ov010_021b4650 cluster.
 */

extern void *func_02045420(int heap, void *p, int size, int d);

void *func_0204537c(void *p, int size) {
    return func_02045420(5, p, size, size);
}
