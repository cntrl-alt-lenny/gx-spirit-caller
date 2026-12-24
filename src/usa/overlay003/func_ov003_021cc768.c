typedef struct { int pad[3]; int count, choice; } State;
typedef struct { int pad[17]; int choice; } Global;
typedef struct { unsigned short x,y; unsigned char w,h; } Rect;
extern Global gOv003_SceneState;
extern int data_02104c0c[];
extern char data_02103fcc[];
extern unsigned short data_02104acc[];
extern Rect gOv003_Buttons[];
extern void *func_02006190(void);
extern int func_02034734(void);
extern int func_020347f4(void);
extern int func_020371b8(int,int,int,int);
extern int Ov003_IsTouchInRect(int,void *);
extern int Ov003_IsReleaseInRect(int,void *);
int Ov003_ChooseHand(int arg) {
    Global *g = &gOv003_SceneState;
    State *s = (State *)arg;
    int i;
    if (data_02104c0c[*(int *)(data_02103fcc+0xc3c)] == 1) {
        g->choice = !func_020347f4();
        s->choice = g->choice;
        return 1;
    }
    if (func_02034734() == 2) {
        s->count++;
        if (s->count >= 600) { g->choice=s->choice; return 1; }
    }
    if (data_02104acc[0x29]) {
        if (data_02104acc[0x2b] & 0x10) {
            s->choice++;
            if (s->choice > 2) s->choice=0;
            func_020371b8(56,-1,0,1);
        } else if (data_02104acc[0x2b] & 0x20) {
            s->choice--;
            if (s->choice < 0) s->choice=2;
            func_020371b8(56,-1,0,1);
        } else if (data_02104acc[0x2a] & 1) {
            g->choice=s->choice; return 1;
        }
    } else if (func_02006190()) {
        for (i=0; i<3; i++) {
            if (Ov003_IsTouchInRect(arg,&gOv003_Buttons[i]) && s->choice != i) {
                s->choice=i;
                func_020371b8(56,-1,0,1);
                return 0;
            }
        }
        return 0;
    } else {
        int j; Rect *rect; for (j=0,rect=gOv003_Buttons; j<3; j++,rect++) { if (Ov003_IsReleaseInRect(arg,rect)) {
                g->choice=s->choice;
                func_020371b8(58,-1,0,1);
                return 1;
            }
        }
    }
    return 0;
}


