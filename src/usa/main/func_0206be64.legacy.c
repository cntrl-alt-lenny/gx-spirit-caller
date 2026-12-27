/* func_0206be64: twin of func_0206bdb4 — different second
 * callee. Style A → .legacy.c.
 */

extern void *SOCLi_GetCtrlPipe(void *a);
extern int SOCLi_SendCommandPacket(void *pipe, void *packet);

int func_0206be64(void *a, void *b) {
    return SOCLi_SendCommandPacket(SOCLi_GetCtrlPipe(a), b);
}
