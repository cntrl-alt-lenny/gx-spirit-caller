/* func_0201d6a4: tail-call wrapper into func_0201d5cc with the
 * 'BGDT' (0x42474454) magic, returning result + 0x1c. Style B
 * with r3-spill push.
 */

extern int func_0201d5cc(int arg, int sig);

int func_0201d6a4(int arg) {
    return func_0201d5cc(arg, 0x42474454) + 0x1c;
}
