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
extern Control data_ov011_021d3f20;
extern Work data_ov011_021d3f5c;
extern Global data_02103fcc;
extern void func_02018e54(int, int, int);
extern void func_0201912c(int);
extern unsigned int func_ov000_021ac680(void *);
extern unsigned func_ov000_021ae3a0(void);
extern int func_02018b14(void);
extern int func_ov011_021cd61c(int, int);
extern int func_ov011_021cc6dc(int, int);
extern void func_020139c8(int);
extern void func_02018b00(int);
extern void func_ov011_021ceef0(void);
extern void func_ov011_021d0858(void);
extern void func_ov011_021c9db8(int);
extern unsigned int func_ov011_021d0f38(int);
extern int func_ov011_021d0f64(int);
extern void func_ov011_021d07c0(void);
int func_ov011_021d0874(void) {
    Work *w = &data_ov011_021d3f5c;
    switch (data_ov011_021d3f20.mode) {
    case 0: func_02018e54(0, -1, -1); break;
    case 1: func_02018e54(0, w->x, w->y); break;
    }
    func_0201912c(w->current);
    if (func_ov000_021ac680(w->a)) {
        data_02103fcc.state = 5;
        data_02103fcc.value = func_ov000_021ae3a0();
    } else if (func_ov000_021ac680(w->b) || func_02018b14() == 4) {
        func_020139c8(func_ov011_021cc6dc(func_ov011_021cd61c(w->current, 2), 0));
        func_02018b00(0);
        w->mode = 1;
        w->current = 2;
        w->old = w->current;
        func_ov011_021ceef0();
        func_02018e54(0, w->x, w->y);
        func_0201912c(w->old);
        func_ov011_021d0858();
        func_ov011_021c9db8(0);
    } else if (func_ov000_021ac680(w->c)) {
        data_02103fcc.state = 2;
        data_02103fcc.value = func_ov000_021ae3a0();
    } else if (func_ov011_021d0f38(w->selection) == 1) {
        switch (func_ov011_021d0f64(w->selection)) {
        case 1: data_02103fcc.state = 0x15; data_02103fcc.value = 0; break;
        case 3: func_ov011_021d0858(); break;
        }
    }
    func_ov011_021d07c0();
    return 1;
}
