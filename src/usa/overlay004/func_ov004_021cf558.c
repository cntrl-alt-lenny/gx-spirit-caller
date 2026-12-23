#include "../game/ov004_core.h"

extern char data_ov004_02291388[], data_02103fcc[];
extern unsigned char data_0210596c[];
extern int func_02034768(void);
extern void *func_02020418(void);
/* Original call supplies no argument despite the pointer-taking definition. */
extern void func_0201d310();
extern void func_0201cffc(void *p);
extern void func_0201d330(void);
extern void *func_0201cfec(void);
extern int func_0201d2f8(void);
extern int func_0201cf8c(void);
extern int func_020347f4(void);
extern int func_02034838(int p0, void *p1, int p2);
extern void func_02012420(int index, unsigned char *src);
extern void func_02012470(int index, unsigned char *dst);
extern int func_02008f08(int mode, int a1, char *a2);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern char *func_0202c06c(int id);
extern int func_ov004_021cef90(void), func_ov004_021cec98(void);
extern void func_ov004_021c9e10(int);
extern void func_ov004_021ced18(void), func_ov004_021cf520(void), func_ov004_021cf2c8(void), func_ov004_021ca0b8(void), func_ov004_021ce10c(void);
extern void func_ov004_021d86ac(void *, char *, int);
extern void func_ov004_021d8be4(void *), func_ov004_021d8c6c(void *), func_ov004_021d9000(void *);
static inline int active(void *p) { int result; if (*(int *)p != 0) result=1; else result=0; return result; }
static inline int mode(void) { return data_ov004_0220b2a0.unk44; }
int func_ov004_021cf558(void) {
    Ov004Scene *b;
    unsigned short msg;
    unsigned short choice[2];
    struct { unsigned short type; unsigned char data[0x124]; } p2;
    struct { unsigned short type; unsigned char data[0x124]; } p1;
    data_ov004_0220b2a0.unk3bd8=-1;
    b=&data_ov004_0220b2a0;
    if (func_02034768()==0) {
        b->nextScreen=0; b->step=0; b->transition=0; b->slide=0;
        if (func_02020418()!=0) { func_0201d310(); func_0201cffc(0); }
        else func_0201d330();
        switch(active(data_ov004_02291388)) { case 0: break; default: func_ov004_021d8be4(data_ov004_02291388); break; }
    } else if (func_ov004_021cef90()==0 && func_0201d2f8()==0 && b->fade==0) {
        if(mode()) {
            switch(b->step) {
            case 4:
                func_0201cffc(0);
                if(b->unk220!=0) {
                    func_ov004_021c9e10(0x100); b->step++;
                    func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(0x101),1);
                    b->unk22c=2;
                }
                break;
            case 5:
                if(b->unk224==0) {
                    b->unk224=1; choice[0]=4; choice[1]=b->unk22c;
                    func_02034838(3,choice,4);
                }
                if(b->unk224!=0) b->unk224++;
                if(b->unk228!=0) b->unk228++;
                if(b->unk224>30 && b->unk228>30) {
                    if(func_ov004_021cec98()!=0) {
                        b->unk234=1;
                        if(b->unk22c==2) {
                            func_0201cffc((void *)3);
                            b->nextScreen=3; b->step=14; b->cardCount[1]=0; b->cardCount[0]=0;
                        }
                    } else { b->unk228=0; b->unk224=0; }
                }
                break;
            }
        } else {
            switch(b->step) {
            case 4:
                func_0201cffc(0);
                if(b->unk220!=0) { func_ov004_021c9e10(0xe1); b->step++; }
                break;
            case 5:
                func_ov004_021ced18();
                if(b->unk224!=0) b->unk224++;
                if(b->unk228!=0) b->unk228++;
                if(b->unk224>30 && b->unk228>30) {
                    if(func_ov004_021cec98()!=0) {
                        b->unk234=1;
                        switch(b->unk22c) {
                        case 0:
                            func_0201cffc((void *)1); b->step=7; func_ov004_021c9e10(0xd4);
                            func_02012420(func_020347f4()==0,data_0210596c); break;
                        case 1:
                            func_0201cffc((void *)2); b->step=7; func_ov004_021c9e10(0xd4);
                            func_02012420(func_020347f4()==0,data_0210596c); break;
                        case 2:
                            func_0201cffc((void *)3); b->nextScreen=3; b->step=14; b->cardCount[1]=0; b->cardCount[0]=0; break;
                        case 3:
                            func_0201cffc((void *)4); b->nextScreen=8; b->step=18; break;
                        case 4:
                            func_0201cffc((void *)5); func_ov004_021c9e10(0xdf);
                            b->step=20; b->unk80=0;
                            func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(0xdf),0); break;
                        }
                    } else {
                        b->unk228=0; b->unk224=0; func_ov004_021c9e10(0xea); func_020371b8(0x42,-1,0,1);
                    }
                }
                break;
            case 7: case 9:
                { int selected=(func_0201cfec()==(void *)2); b->unk230=selected; b->unk22c=selected; } b->unk234=1;
                if(b->unk220!=0) {
                    if(func_0201cf8c()!=0) { p2.type=6; func_02012470(0,p2.data); func_02034838(3,&p2,0x126); }
                    func_ov004_021c9e10(0xd4); b->step++;
                }
                break;
            case 19:
                if(*(int *)(data_02103fcc+0x3c)>=0) {
                    p1.type=17; func_02008f08(0,*(int *)(data_02103fcc+0x3c),(char *)p1.data); func_02034838(3,&p1,0x126);
                } else { msg=18; func_02034838(3,&msg,2); }
                b->step=4; b->unk230=0; b->unk22c=0; b->unk220=0; b->unk228=0; b->unk224=0;
                func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(0xdf),0);
                break;
            case 22:
                b->step=4; b->unk220=1; func_ov004_021d8be4(data_ov004_02291388); break;
            }
        }
    }
    func_ov004_021d8c6c(data_ov004_02291388);
    if(data_ov004_0220b2a0.unk44!=0) func_ov004_021cf520(); else func_ov004_021cf2c8();
    func_ov004_021ca0b8(); func_ov004_021d9000(data_ov004_02291388); func_ov004_021ce10c();
    return 0;
}
