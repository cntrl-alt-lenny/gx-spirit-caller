/* func_0201d680: helper-call + null-check + shift. Ternary form drives
 * mwcc to emit the predicated body BEFORE the moveq fallback (matching
 * orig's `ldrne; movne; moveq; bx lr` order).
 */

extern void *func_0201d5cc(void *self, unsigned int tag);

int func_0201d680(void *self) {
    int *p = (int *)func_0201d5cc(self, 0x50414c54u);
    return (p != 0) ? (p[2] << 1) : 0;
}
