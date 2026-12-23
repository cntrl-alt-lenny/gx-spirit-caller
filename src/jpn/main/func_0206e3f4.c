/* func_0206e3f4: round up to a multiple of 4.
 *   add r0,r0,#3; bic r0,r0,#3; bx lr
 */

int func_0206e3f4(int x) {
    return (x + 3) & ~3;
}
