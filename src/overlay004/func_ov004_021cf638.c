extern char data_ov004_022915e8[], data_021040ac[];
extern unsigned char data_02105a4c[];
extern int func_020347b8(void);
extern void *func_0202046c(void);
/* Original call supplies no argument despite the pointer-taking definition. */
extern void func_0201d364();
extern void func_0201d050(void *p);
extern void func_0201d384(void);
extern void *func_0201d040(void);
extern int func_0201d34c(void);
extern int func_0201cfe0(void);
extern int func_02034844(void);
extern int func_02034888(int p0, void *p1, int p2);
extern void func_02012454(int index, unsigned char *src);
extern void func_020124a4(int index, unsigned char *dst);
extern int func_02008f24(int mode, int a1, char *a2);
extern int func_02037208(int a0, int r1, int r2, int r3);
extern char *func_0202c0c0(int);
extern int func_ov004_021cf070(void), func_ov004_021ced78(void);
extern void func_ov004_021c9ef0(int);
extern void func_ov004_021cedf8(void), func_ov004_021cf600(void), func_ov004_021cf3a8(void), func_ov004_021ca198(void), func_ov004_021ce1ec(void);
extern void func_ov004_021d8798(void *, char *, int);
extern void func_ov004_021d8cd0(void *), func_ov004_021d8d58(void *), func_ov004_021d9134(void *);
static inline int active(void *p) { int result; if (*(int *)p != 0) result=1; else result=0; return result; }
typedef struct {
    char pad0[0x44];
    int unk44;
    int nextScreen;
    char pad4c[0x8];
    int step;
    int unk58;
    int fade;
    char pad60[0x20];
    int unk80;
    char pad84[0x8];
    int unk8c;
    char pad90[0x190];
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    char pad238[0x39a0];
    int unk3bd8;
    char pad3bdc[0x30];
    int cardCount;
    int unk3c10;
} State;
extern State data_ov004_0220b500;
static inline int mode(void) { return data_ov004_0220b500.unk44; }
int func_ov004_021cf638(void) {
    State *b;
    unsigned short msg;
    unsigned short choice[2];
    struct { unsigned short type; unsigned char data[0x124]; } p2;
    struct { unsigned short type; unsigned char data[0x124]; } p1;
    data_ov004_0220b500.unk3bd8=-1;
    b=&data_ov004_0220b500;
    if (func_020347b8()==0) {
        b->nextScreen=0; b->step=0; b->unk58=0; b->unk8c=0;
        if (func_0202046c()!=0) { func_0201d364(); func_0201d050(0); }
        else func_0201d384();
        switch(active(data_ov004_022915e8)) { case 0: break; default: func_ov004_021d8cd0(data_ov004_022915e8); break; }
    } else if (func_ov004_021cf070()==0 && func_0201d34c()==0 && b->fade==0) {
        if(mode()) {
            switch(b->step) {
            case 4:
                func_0201d050(0);
                if(b->unk220!=0) {
                    func_ov004_021c9ef0(0x100); b->step++;
                    func_ov004_021d8798(data_ov004_022915e8,func_0202c0c0(0x101),1);
                    b->unk22c=2;
                }
                break;
            case 5:
                if(b->unk224==0) {
                    b->unk224=1; choice[0]=4; choice[1]=b->unk22c;
                    func_02034888(3,choice,4);
                }
                if(b->unk224!=0) b->unk224++;
                if(b->unk228!=0) b->unk228++;
                if(b->unk224>30 && b->unk228>30) {
                    if(func_ov004_021ced78()!=0) {
                        b->unk234=1;
                        if(b->unk22c==2) {
                            func_0201d050((void *)3);
                            b->nextScreen=3; b->step=14; b->unk3c10=0; b->cardCount=0;
                        }
                    } else { b->unk228=0; b->unk224=0; }
                }
                break;
            }
        } else {
            switch(b->step) {
            case 4:
                func_0201d050(0);
                if(b->unk220!=0) { func_ov004_021c9ef0(0xe1); b->step++; }
                break;
            case 5:
                func_ov004_021cedf8();
                if(b->unk224!=0) b->unk224++;
                if(b->unk228!=0) b->unk228++;
                if(b->unk224>30 && b->unk228>30) {
                    if(func_ov004_021ced78()!=0) {
                        b->unk234=1;
                        switch(b->unk22c) {
                        case 0:
                            func_0201d050((void *)1); b->step=7; func_ov004_021c9ef0(0xd4);
                            func_02012454(func_02034844()==0,data_02105a4c); break;
                        case 1:
                            func_0201d050((void *)2); b->step=7; func_ov004_021c9ef0(0xd4);
                            func_02012454(func_02034844()==0,data_02105a4c); break;
                        case 2:
                            func_0201d050((void *)3); b->nextScreen=3; b->step=14; b->unk3c10=0; b->cardCount=0; break;
                        case 3:
                            func_0201d050((void *)4); b->nextScreen=8; b->step=18; break;
                        case 4:
                            func_0201d050((void *)5); func_ov004_021c9ef0(0xdf);
                            b->step=20; b->unk80=0;
                            func_ov004_021d8798(data_ov004_022915e8,func_0202c0c0(0xdf),0); break;
                        }
                    } else {
                        b->unk228=0; b->unk224=0; func_ov004_021c9ef0(0xea); func_02037208(0x42,-1,0,1);
                    }
                }
                break;
            case 7: case 9:
                { int selected=(func_0201d040()==(void *)2); b->unk230=selected; b->unk22c=selected; } b->unk234=1;
                if(b->unk220!=0) {
                    if(func_0201cfe0()!=0) { p2.type=6; func_020124a4(0,p2.data); func_02034888(3,&p2,0x126); }
                    func_ov004_021c9ef0(0xd4); b->step++;
                }
                break;
            case 19:
                if(*(int *)(data_021040ac+0x3c)>=0) {
                    p1.type=17; func_02008f24(0,*(int *)(data_021040ac+0x3c),(char *)p1.data); func_02034888(3,&p1,0x126);
                } else { msg=18; func_02034888(3,&msg,2); }
                b->step=4; b->unk230=0; b->unk22c=0; b->unk220=0; b->unk228=0; b->unk224=0;
                func_ov004_021d8798(data_ov004_022915e8,func_0202c0c0(0xdf),0);
                break;
            case 22:
                b->step=4; b->unk220=1; func_ov004_021d8cd0(data_ov004_022915e8); break;
            }
        }
    }
    func_ov004_021d8d58(data_ov004_022915e8);
    if(data_ov004_0220b500.unk44!=0) func_ov004_021cf600(); else func_ov004_021cf3a8();
    func_ov004_021ca198(); func_ov004_021d9134(data_ov004_022915e8); func_ov004_021ce1ec();
    return 0;
}







