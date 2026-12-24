typedef struct {
    unsigned kind;
    unsigned result;
    unsigned arg;
} Rec;

extern unsigned func_02021bdc(unsigned a);
extern unsigned func_020234a4(unsigned a);
extern unsigned func_02023fd0(unsigned a);
extern unsigned func_02024520(unsigned a);
extern unsigned func_0202707c(unsigned a);
extern unsigned func_0202873c(unsigned a);
extern unsigned func_0202a228(unsigned a);

int Script_CreateObjects(char *base, unsigned *list) {
    int n;
    Rec *r;
    unsigned *p;
    r = (Rec *)(base + 0x18);
    p = list;
    p++;
    for (n = 0; n < 0x80; n++, r++) {
        unsigned w = *p;
        if ((w >> 24) == 0xf0) {
            break;
        }
        r->arg = w;
        r->kind = p[1];
        p += 2;
        switch (r->kind) {
        case 0:
            r->result = func_02021bdc(r->arg);
            break;
        case 1:
            r->result = func_020234a4(r->arg);
            break;
        case 2:
            r->result = func_02023fd0(r->arg);
            break;
        case 3:
            r->result = func_02024520(r->arg);
            break;
        case 4:
            r->result = func_0202707c(r->arg);
            break;
        case 5:
            r->result = func_0202873c(r->arg);
            break;
        case 6:
            r->result = func_0202a228(r->arg);
            break;
        default:
            n--;
            r--;
            break;
        }
    }
    return n;
}
