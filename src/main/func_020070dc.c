/* func_020070dc: textbook strlen over signed char (ldrsb post-increment).
 *   ldrsb r1,[r0],#1; cmp; beq end
 * loop: ldrsb r1,[r0],#1; add r2,#1; cmp; bne loop
 * Counts bytes before the terminating NUL.
 */
int func_020070dc(signed char *s) {
    int n = 0;
    while (*s++ != 0) {
        n++;
    }
    return n;
}
