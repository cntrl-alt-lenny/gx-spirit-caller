/* Gp_DestroyConnection: stmfd-only prologue + nested null-checks + helper.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     cmp r0, #0; addeq sp,#4; ldmeqia
 *     ldr r1, [r0, #0]; cmp r1, #0
 *     addeq sp,#4; ldmeqia
 *     bl Gpi_FreeConnection(self)
 *     pop
 */
extern void Gpi_FreeConnection(void *self);

void Gp_DestroyConnection(void **pp) {
    if (pp == 0) return;
    if (*pp == 0) return;
    Gpi_FreeConnection(pp);
}
