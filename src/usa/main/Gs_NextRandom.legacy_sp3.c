/* Gs_NextRandom: stmfd-only prologue + *data = helper(*data).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r0, [pool]; ldr r0, [r0, #0]  ; r0 = *data
 *     bl Gs_StepRandom(*data)
 *     ldr r1, [pool]; str r0, [r1, #0]  ; *data = helper_ret
 *     pop
 */
extern int gGsRandomSeed;
extern unsigned int Gs_StepRandom(unsigned int seed);

int Gs_NextRandom(void) {
    return gGsRandomSeed = Gs_StepRandom(gGsRandomSeed);
}
