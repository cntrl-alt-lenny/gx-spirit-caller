extern int func_0201e790(void *p);
extern void func_0201e798(void *p, int value);
extern void func_0201e7ac(void *p, int unused1);
extern int NNS_G2dTickCellAnimation(void *p, int unused1);
extern short data_020bee8c[][2];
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
void func_ov000_021aca18(struct State *s) {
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
            if (func_0201e790(*p) == 0) {
                func_0201e7ac(*p, 0);
                func_0201e798(*p, 1);
            } else {
                NNS_G2dTickCellAnimation(*p, 0x1000);
            }
        } else {
            func_0201e7ac(*p, 0);
        }
    }
    target = s->target;
    current = s->current;
    if (current == target) return;
    current++;
    s->current = (unsigned char)current;
    sine = data_020bee8c[(current << 14) / target >> 4][0];
    s->x = s->startX + (int)(((long long)s->deltaX * sine + 0x800) >> 12);
    s->y = s->startY + (int)(((long long)s->deltaY * sine + 0x800) >> 12);
}
