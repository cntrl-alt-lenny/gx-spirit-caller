typedef struct { int pad[3]; int count; } State;
typedef struct { int pad[19]; int choice; int side; int pad54; int ready; } Global;
typedef struct { unsigned short x,y; unsigned char w,h; } Rect;
extern Global data_ov003_021cf580;
extern int data_02104c0c[];
extern char data_02103fcc[];
extern unsigned short data_02104acc[];
extern Rect data_ov003_021cf078[];
extern void *func_02006190(void);
extern int func_02034734(void);
extern int func_020371b8(int,int,int,int);
extern int func_020a9828(void);
extern int func_ov003_021cee3c(int,int,int);
extern int func_ov003_021ceeb0(int,void *);
extern int func_ov003_021cef28(int,void *);
int func_ov003_021cc94c(int arg) {
    Global *g = &data_ov003_021cf580;
    State *s = (State *)arg;
    int old, i;
    switch (data_02104c0c[*(int *)(data_02103fcc+0xc3c) ^ (g->side < 0)]) {
    case 1:
        old = g->choice;
        s->count++;
        if (s->count < 32) g->choice = (s->count / 8) & 1;
        else g->choice = (func_020a9828() % 4) > 0;
        if (g->choice != old) func_ov003_021cee3c(arg,g->choice,0);
        if (s->count >= 32) func_020371b8(58,-1,0,1);
        return s->count >= 32;
    case 2:
        if (g->ready) func_020371b8(58,-1,0,1);
        return g->ready;
    default:
        if (func_02034734() == 2) {
            s->count++;
            if (s->count >= 600) { func_020371b8(58,-1,0,1); return 1; }
        }
        if (data_02104acc[0x52/2]) {
            if (data_02104acc[0x56/2] & 0xc0) {
                g->choice = 1-g->choice;
                func_ov003_021cee3c(arg,g->choice,0);
                func_020371b8(56,-1,0,1);
            } else if (data_02104acc[0x54/2] & 1) { func_020371b8(58,-1,0,1); return 1; }
        } else if (func_02006190()) {
            for (i=0;i<2;i++) {
                if (func_ov003_021ceeb0(arg,&data_ov003_021cf078[i+3]) && g->choice != i) {
                    g->choice=i;
                    func_ov003_021cee3c(arg,i,0);
                    func_020371b8(56,-1,0,1);
                    return 0;
                }
            }
            return 0;
        } else {
            for (i=0;i<2;i++) {
                if (func_ov003_021cef28(arg,&data_ov003_021cf078[i+3])) { func_020371b8(58,-1,0,1); return 1; }
            }
        }
    }
    return 0;
}

