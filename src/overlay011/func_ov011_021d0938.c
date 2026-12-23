typedef struct { char pad[0x2a0]; int mode; } Control;
typedef struct { char pad[0x3c]; int state; int value; } Global;
typedef struct {
    char pad[0x178];
    char a[0x14];
    char b[0x14];
    char c[0x7c];
    int x, y;
    char pad2[0x34];
    unsigned int low258 : 10;
    unsigned int selection : 8;
    unsigned int high258 : 14;
    char pad3[8];
    int mode;
    unsigned int low268 : 5;
    unsigned int old : 4;
    unsigned int current : 4;
    unsigned int high268 : 19;
} Work;
extern Control data_ov011_021d4000;
extern Work data_ov011_021d403c;
extern Global data_021040ac;
extern void func_02018e88(int, int, int);
extern void func_02019160(int);
extern unsigned int func_ov000_021ac760(void *);
extern unsigned func_ov000_021ae4ac(void);
extern int func_02018b48(void);
extern int func_ov011_021cd6e0(int, int);
/* Its definition is typed void, but this caller consumes r0 (as func_ov011_021cc7dc does). */
extern int func_ov011_021cc7a0(int, int);
extern void func_020139fc(int);
extern void func_02018b34(int);
extern void func_ov011_021cefb4(void);
extern void func_ov011_021d091c(void);
extern void func_ov011_021c9e98(int);
extern unsigned int func_ov011_021d0ffc(int);
extern int func_ov011_021d1028(int);
extern void func_ov011_021d0884(void);
int func_ov011_021d0938(void) {
    Work *w = &data_ov011_021d403c;
    switch (data_ov011_021d4000.mode) {
    case 0: func_02018e88(0, -1, -1); break;
    case 1: func_02018e88(0, w->x, w->y); break;
    }
    func_02019160(w->current);
    if (func_ov000_021ac760(w->a)) {
        data_021040ac.state = 5;
        data_021040ac.value = func_ov000_021ae4ac();
    } else if (func_ov000_021ac760(w->b) || func_02018b48() == 4) {
        func_020139fc(func_ov011_021cc7a0(func_ov011_021cd6e0(w->current, 2), 0));
        func_02018b34(0);
        w->mode = 1;
        w->current = 2;
        w->old = w->current;
        func_ov011_021cefb4();
        func_02018e88(0, w->x, w->y);
        func_02019160(w->old);
        func_ov011_021d091c();
        func_ov011_021c9e98(0);
    } else if (func_ov000_021ac760(w->c)) {
        data_021040ac.state = 2;
        data_021040ac.value = func_ov000_021ae4ac();
    } else if (func_ov011_021d0ffc(w->selection) == 1) {
        switch (func_ov011_021d1028(w->selection)) {
        case 1: data_021040ac.state = 0x15; data_021040ac.value = 0; break;
        case 3: func_ov011_021d091c(); break;
        }
    }
    func_ov011_021d0884();
    return 1;
}
