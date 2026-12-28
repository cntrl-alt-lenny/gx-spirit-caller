/* func_020338a8: drop arg 0, pass arg 1 as new arg 0 (`mov r0, r1`).
 *
 *     ldr ip, =Dwc_ClosePlayerConnection
 *     mov r0, r1
 *     bx ip
 */
extern int Dwc_ClosePlayerConnection(int key);
int func_020338a8(int unused, int b) {
    return Dwc_ClosePlayerConnection(b);
}
