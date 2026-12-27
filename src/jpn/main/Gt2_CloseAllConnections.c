/* Gt2_CloseAllConnections: tail-call GsHash_VisitItems(p->_c, &func_020624d8, 0). */

extern void func_020624d8(int *p);
extern void GsHash_VisitItems(int a, void (*fn)(int *p), int c);

void Gt2_CloseAllConnections(int *p) {
    GsHash_VisitItems(p[3], func_020624d8, 0);
}
