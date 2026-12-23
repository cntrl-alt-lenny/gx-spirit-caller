#include "../game/match_record.h"

extern void func_02049868(int);
extern int func_02048fc4(int, char *, char *);
extern int func_020490ac(int);
extern int func_0204ab14(int);
extern void func_0204b034(void);
extern int func_0204b05c(int);
extern void func_0204bae8(int, int);
extern void func_0204be8c(void);
extern int func_0204cf08(int, int, int);
/* The original caller tests r0; the existing void definition omits the forwarded result. */
extern int func_0204d3c4(int);
extern int func_0204ea5c(unsigned char, void *, int, int, const int *, int);
extern void func_0204f20c(void);
extern int func_0204f7ac(void);
extern void func_02065dcc(void);
typedef struct Mgr Mgr;
extern void func_02067368(Mgr *);
extern int func_02068c64(char *);
typedef struct F02068f54 F02068f54;
extern void func_02068ee0(F02068f54 *);
extern long long OS_GetTick(void);
extern char data_020ff8e4[];
extern unsigned char data_0219dbac[];
#define P(o) (*(void **)((char *)func_0204987c()+(o)))
#define A(o) ((int *)((char *)func_0204987c()+(o)))
#define H(o) ((unsigned short *)((char *)func_0204987c()+(o)))
#define C(o) ((unsigned char *)func_0204987c()+(o))

void func_0204c398(unsigned int action) {
    int values[5];
    int count = 3;
    int cleanup = 0;
    int i;
    switch (action) {
    case 0:
        if (func_0204987c()->unk19c < func_0204987c()->count-1) {
            func_02049868(13);
            values[0] = A(0xf4)[func_0204987c()->unk19c+1];
            values[1] = func_0204987c()->unk19c+1;
            values[2] = C(0x2c8)[func_0204987c()->unk19c+1];
            values[3] = A(0x24)[func_0204987c()->unk19c+1];
            values[4] = H(0xa4)[func_0204987c()->unk19c+1];
            count = 5;
        } else {
            func_0204987c()->unk17=0;
            func_0204987c()->unk20=0;
            func_02067368(func_0204987c()->unk10);
            if (func_0204987c()->mode==0) func_02049868(3);
            else if (func_0204987c()->mode==1) func_02049868(4);
            else func_02049868(10);
            func_0204987c()->unk19c=0;
            if (func_0204987c()->mode==2 || func_0204987c()->count==func_0204987c()->unk16) {
                if (func_0204987c()->mode==2) func_0204987c()->unk204=A(0xf4)[func_0204987c()->count];
                else {func_0204987c()->unk204=0; func_0204987c()->unkf4[0]=func_0204987c()->unk1f8;}
                func_02049868(16);
                func_0204987c()->unk1cc=0;
                for(i=1;i<=func_0204987c()->count;i++) func_0204bae8(C(0x2c8)[i],2);
            } else {
                values[0]=0;
                values[1]=func_0204987c()->count;
                values[2]=C(0x2c8)[func_0204987c()->count];
                if(func_0204987c()->mode==0) {
                    char *p;
                    long long t;
                    func_0204987c()->unke8=2;
                    p=(char *)func_0204987c();
                    t=OS_GetTick();
                    *(int *)(p+0xec)=(int)t;
                    *(int *)(p+0xf0)=(int)(t>>32);
                } else if(func_0204987c()->mode==1) {
                    func_0204cf08(1,0,0);
                    if(func_0204987c()->unk19e==0 && func_0204987c()->count>=2) {
                        if(func_0204987c()->unk1d4!=(func_0204b05c(0)&~(1<<C(0x2c8)[func_0204987c()->count]))) {
                            func_0204be8c();
                            break;
                        }
                    }
                }
            }
            if(func_0204987c()->mode!=2) cleanup=1;
        }
        if(func_0204987c()->state!=16) {
            if (func_0204d3c4(func_0204ea5c(8,((void **)((char *)func_0204987c()+0xf4))[func_0204987c()->count],A(0x24)[func_0204987c()->count],H(0xa4)[func_0204987c()->count],values,count))!=0) return;
            func_0204987c()->unk3c5=0;
        }
        break;
    case 1:
        func_02049868(1);
        if(func_0204987c()->mode==3) func_0204987c()->unk204=A(0xf4)[func_0204987c()->count];
        cleanup=1;
        break;
    case 2:
        func_02049868(1);
        if(func_0204987c()->mode==0 || func_0204987c()->mode==1) {func_0204987c()->unk17=1;func_0204987c()->unk20=func_0204987c()->unk1f8;}
        func_0204b034();
        if(func_0204987c()->count>1) {
            if(func_0204d3c4(func_0204ea5c(9,P(0xf4),A(0x24)[0],H(0xa4)[0],&A(0xf4)[func_0204987c()->count-1],1))!=0) return;
        }
        break;
    case 3:
        func_02049868(1);
        func_0204b034();
        func_0204987c()->unk204=0;
        cleanup=1;
        break;
    case 4:
        if(func_0204987c()->mode!=2) func_02048fc4(2,data_020ff8e4,0);
        {
            int zero = func_0204987c()->unk204==0;

            int key;
            char *p=(char *)func_0204987c();
            key=func_020490ac(func_0204987c()->unk204);
            (*(void (**)(int,int,int,int,int,int))(p+0x45c))(0,0,zero,0,key,func_0204987c()->unk460);
        }
        if(func_0204987c()->mode==0 || func_0204987c()->mode==1) func_0204f20c();
        else {
            if(func_0204987c()->unke4!=0) {func_02068ee0(P(0xe4));func_0204987c()->unke4=0;}
            func_02065dcc();
            if(func_0204987c()->mode==2) {
                if(func_0204ab14(func_0204f7ac())!=0) return;
                if(data_0219dbac[0]==1) data_0219dbac[1]=1;
                func_02049868(10);
            } else func_02049868(1);
            func_0204987c()->unk204=0;
        }
        func_0204987c()->unk1a1=0;
        break;
    }
    if(cleanup && func_0204987c()->mode!=3) func_02068c64(P(0xe4));
}
