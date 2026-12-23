/* func_020332b4: read 2 adjacent ints (offsets 0xdf4 / 0xdf8) and
 * return them packed as a long-long via r0/r1.
 *
 *     ldr r2, [r0, #0xdf4]
 *     ldr r1, [r0, #0xdf8]
 *     mov r0, r2
 *     bx  lr
 *
 * The mov r0, r2 (rather than ldr r0, [r0, #0xdf4] directly) is
 * forced because mwcc loaded r2 first to keep r1 free for the
 * upper-half load before clobbering r0.
 */

typedef struct {
    char         _pad[0xdf4];
    unsigned int f_df4;
    unsigned int f_df8;
} state_df4_t;

unsigned long long func_020332b4(state_df4_t *p) {
    return *(unsigned long long *)&p->f_df4;
}
