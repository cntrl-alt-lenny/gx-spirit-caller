/* push {r4, lr}; mov r4, r0
 *   ldr r1, [r4]; mov r0, #0; bl func_0206b408       ; (0, self->f0)
 *   ldr r1, [r4, #4]; mov r0, #0; bl func_0206b408   ; (0, self->f4)
 *   pop
 */

struct F020685a4 {
    int f0;
    int f4;
};

extern void func_0206b408(void *self, int y);

void func_02068530(struct F020685a4 *self) {
    func_0206b408(0, self->f0);
    func_0206b408(0, self->f4);
}
