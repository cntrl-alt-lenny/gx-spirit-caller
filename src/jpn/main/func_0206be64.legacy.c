/* func_0206be64: twin of func_0206bdb4 — different second
 * callee. Style A → .legacy.c.
 */

extern int SOCLi_GetCtrlPipe(int a, int b);
extern int SOCLi_SendCommandPacket(int a, int b);

int func_0206be64(int a, int b) {
    return SOCLi_SendCommandPacket(SOCLi_GetCtrlPipe(a, b), b);
}
