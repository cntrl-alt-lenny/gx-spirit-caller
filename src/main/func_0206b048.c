/* func_0206b048 (default mwcc 2.0/sp1p5, leaf).
 * Write one byte through p->cur, increment *counter, advance p->cur.
 * VERIFIED byte-exact vs target (no frame; bx lr). */
struct P { unsigned char *cur; };

void func_0206b048(struct P *p, int ch, int *counter) {
    *p->cur = (unsigned char)ch;
    (*counter)++;
    p->cur++;
}
