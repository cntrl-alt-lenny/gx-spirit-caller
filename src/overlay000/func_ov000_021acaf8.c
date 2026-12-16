extern int func_0201e7e4(void *p);
extern void func_0201e7ec(void *p, int value);
extern void func_0201e800(void *p, int unused1);
extern int func_0207fd28(void *p, int unused1);
extern int func_020b3870(int numerator, int denominator);
extern short data_020bef80[][2];
struct State {
    char pad0[8];
    void *handles[30];
    int x, y, startX, startY, deltaX, deltaY;
    unsigned : 8;
    unsigned index : 4;
    unsigned : 13;
    unsigned third : 1;
    unsigned second : 1;
    unsigned : 1;
    unsigned active : 1;
    unsigned : 3;
    unsigned current : 8;
    unsigned target : 8;
    unsigned : 16;
};
void func_ov000_021acaf8(struct State *s) {
    int i;
    void **p;
    int enabled;
    int target;
    int current;
    int sine;
    if (!s->active) return;
    p = &s->handles[s->index * 3];
    for (i = 0; i < 3; i++, p++) {
        enabled = 1;
        switch (i) {
        case 1: enabled = s->second; break;
        case 2: enabled = s->third; break;
        }
        if (enabled) {
            if (func_0201e7e4(*p) == 0) {
                func_0201e800(*p, 0);
                func_0201e7ec(*p, 1);
            } else {
                func_0207fd28(*p, 0x1000);
            }
        } else {
            func_0201e800(*p, 0);
        }
    }
    target = s->target;
    current = s->current;
    if (current == target) return;
    current++;
    s->current = (unsigned char)current;
    sine = data_020bef80[func_020b3870(current << 14, target) >> 4][0];
    s->x = s->startX + (int)(((long long)s->deltaX * sine + 0x800) >> 12);
    s->y = s->startY + (int)(((long long)s->deltaY * sine + 0x800) >> 12);
}
