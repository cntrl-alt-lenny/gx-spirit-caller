/* func_ov002_0229cc24: minimal pass-through thunk to Link_IsConnected. Cross-module thunk (overlay →
 * main).
 */

extern int Link_IsConnected(void);

int func_ov002_0229cc24(void) {
    return Link_IsConnected();
}
