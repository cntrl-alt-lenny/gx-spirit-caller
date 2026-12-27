/* Ov002_IsDuelLinkConnected: minimal pass-through thunk to Link_IsConnected. Cross-module thunk
 * (overlay → main).
 */

extern int Link_IsConnected(void);

int Ov002_IsDuelLinkConnected(void) {
    return Link_IsConnected();
}
