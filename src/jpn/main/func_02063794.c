/* func_02063794: p2==2 selects a lookup-then-dispatch path, else a
 * direct self-only dispatch. Both booleanize the callee's result. */

extern int func_02064364(void *self);
extern unsigned int func_02064430(unsigned char *data, int offset);
extern int func_02064228(void *self, int value);

int func_02063794(void *self, unsigned char *p1, int p2) {
    unsigned int r;
    if (p2 == 2) goto L_110;

    return func_02064364(self) != 0;

L_110:
    r = func_02064430(p1, 0);
    return func_02064228(self, r) != 0;
}
