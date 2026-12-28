/* Gt2_CloseTableEntry: tail-call Gt2_CloseConnectionNow with `*p` (deref 1st arg). */
extern void Gt2_CloseConnectionNow(int a);
void Gt2_CloseTableEntry(int *p) {
    Gt2_CloseConnectionNow(*p);
}
