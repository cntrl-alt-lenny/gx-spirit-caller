/* GsServerList_InitServerArray: C-42 — single helper + struct field stores.
 *
 *   push {r4, lr}; mov r4, r0
 *   mov r0, #4; mov r1, #100; mov r2, #0
 *   bl DArray_CreateArray(4, 100, 0)
 *   str r0, [r4, #4]
 *   mov r0, #0; str r0, [r4, #1488]
 *   pop
 */

struct F0206b568 {
    char pad0[4];
    void *f4;
    char pad8[1480];
    int f5d0;
};

extern void *DArray_CreateArray(int elemSize, int count, void (*extra)(void *));

void GsServerList_InitServerArray(struct F0206b568 *self) {
    self->f4 = DArray_CreateArray(4, 100, 0);
    self->f5d0 = 0;
}
