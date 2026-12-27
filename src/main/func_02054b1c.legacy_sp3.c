/* func_02054b1c: stmfd-only prologue + *data = helper(*data).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r0, [pool]; ldr r0, [r0, #0]  ; r0 = *data
 *     bl func_02054b44(*data)
 *     ldr r1, [pool]; str r0, [r1, #0]  ; *data = helper_ret
 *     pop
 */
extern int data_020ffbd4;
extern int func_02054b44(int seed);

int func_02054b1c(void) {
    return data_020ffbd4 = func_02054b44(data_020ffbd4);
}
