/* Ov002_IsDuelLinkConnected: minimal pass-through thunk to Link_IsConnected.
 * Cross-module thunk (overlay → main). Tests whether mwcc-C also handles
 * cross-module pool relocs cleanly (.s pipeline tripped on these in wave 9).
 */

extern int Link_IsConnected(void);

int Ov002_IsDuelLinkConnected(void) {
    return Link_IsConnected();
}
