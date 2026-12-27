/* Gt2_CloseAllConnections: tail-call GsHash_VisitItems(p->_c, &func_0206254c, 0).
 *
 *     ldr ip, .L_02062544    ; GsHash_VisitItems
 *     ldr r0, [r0, #0xc]     ; arg0 = p->_c
 *     ldr r1, .L_02062548    ; arg1 = &func_0206254c
 *     mov r2, #0x0
 *     bx  ip
 */

extern void func_0206254c(int *p);
extern void GsHash_VisitItems(int a, void (*fn)(int *p), int c);

void Gt2_CloseAllConnections(int *p) {
    GsHash_VisitItems(p[3], func_0206254c, 0);
}
