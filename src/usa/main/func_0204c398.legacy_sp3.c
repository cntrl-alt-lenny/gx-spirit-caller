#include "../game/match_record.h"

extern void DwcMatch_SetState(int);
extern int DwcFriends_SetPresence(int, char *, char *);
extern int DwcFriends_FindFriendIndex(int);
extern int DwcMatch_CheckGpResult(int);
extern void func_0204b034(void);
extern int func_0204b05c(int);
extern void func_0204bae8(int, int);
extern void func_0204be8c(void);
extern int func_0204cf08(int, int, int);
/* The original caller tests r0; the existing void definition omits the forwarded result. */
extern int DwcMatch_CheckCommandResult(int);
extern int func_0204ea5c(unsigned char, void *, int, int, const int *, int);
extern void func_0204f20c(void);
extern int func_0204f7ac(void);
extern void GsNat_FreeNegotiations(void);
typedef struct Mgr Mgr;
extern void GsReport_ReportStateChange(Mgr *);
extern int func_02068c64(char *);
typedef struct F02068f54 F02068f54;
extern void GsBrowser_FreeBrowser(F02068f54 *);
extern long long OS_GetTick(void);
extern char data_020ff8e4[];
extern unsigned char data_0219dbac[];
#define P(o) (*(void **)((char *)DwcMatch_GetWork()+(o)))
#define A(o) ((int *)((char *)DwcMatch_GetWork()+(o)))
#define H(o) ((unsigned short *)((char *)DwcMatch_GetWork()+(o)))
#define C(o) ((unsigned char *)DwcMatch_GetWork()+(o))

void func_0204c398(unsigned int action) {
    int values[5];
    int count = 3;
    int cleanup = 0;
    int i;
    switch (action) {
    case 0:
        if (DwcMatch_GetWork()->unk19c < DwcMatch_GetWork()->count-1) {
            DwcMatch_SetState(13);
            values[0] = A(0xf4)[DwcMatch_GetWork()->unk19c+1];
            values[1] = DwcMatch_GetWork()->unk19c+1;
            values[2] = C(0x2c8)[DwcMatch_GetWork()->unk19c+1];
            values[3] = A(0x24)[DwcMatch_GetWork()->unk19c+1];
            values[4] = H(0xa4)[DwcMatch_GetWork()->unk19c+1];
            count = 5;
        } else {
            DwcMatch_GetWork()->unk17=0;
            DwcMatch_GetWork()->unk20=0;
            GsReport_ReportStateChange(DwcMatch_GetWork()->unk10);
            if (DwcMatch_GetWork()->mode==0) DwcMatch_SetState(3);
            else if (DwcMatch_GetWork()->mode==1) DwcMatch_SetState(4);
            else DwcMatch_SetState(10);
            DwcMatch_GetWork()->unk19c=0;
            if (DwcMatch_GetWork()->mode==2 || DwcMatch_GetWork()->count==DwcMatch_GetWork()->unk16) {
                if (DwcMatch_GetWork()->mode==2) DwcMatch_GetWork()->unk204=A(0xf4)[DwcMatch_GetWork()->count];
                else {DwcMatch_GetWork()->unk204=0; DwcMatch_GetWork()->unkf4[0]=DwcMatch_GetWork()->unk1f8;}
                DwcMatch_SetState(16);
                DwcMatch_GetWork()->unk1cc=0;
                for(i=1;i<=DwcMatch_GetWork()->count;i++) func_0204bae8(C(0x2c8)[i],2);
            } else {
                values[0]=0;
                values[1]=DwcMatch_GetWork()->count;
                values[2]=C(0x2c8)[DwcMatch_GetWork()->count];
                if(DwcMatch_GetWork()->mode==0) {
                    char *p;
                    long long t;
                    DwcMatch_GetWork()->unke8=2;
                    p=(char *)DwcMatch_GetWork();
                    t=OS_GetTick();
                    *(int *)(p+0xec)=(int)t;
                    *(int *)(p+0xf0)=(int)(t>>32);
                } else if(DwcMatch_GetWork()->mode==1) {
                    func_0204cf08(1,0,0);
                    if(DwcMatch_GetWork()->unk19e==0 && DwcMatch_GetWork()->count>=2) {
                        if(DwcMatch_GetWork()->unk1d4!=(func_0204b05c(0)&~(1<<C(0x2c8)[DwcMatch_GetWork()->count]))) {
                            func_0204be8c();
                            break;
                        }
                    }
                }
            }
            if(DwcMatch_GetWork()->mode!=2) cleanup=1;
        }
        if(DwcMatch_GetWork()->state!=16) {
            if (DwcMatch_CheckCommandResult(func_0204ea5c(8,((void **)((char *)DwcMatch_GetWork()+0xf4))[DwcMatch_GetWork()->count],A(0x24)[DwcMatch_GetWork()->count],H(0xa4)[DwcMatch_GetWork()->count],values,count))!=0) return;
            DwcMatch_GetWork()->unk3c5=0;
        }
        break;
    case 1:
        DwcMatch_SetState(1);
        if(DwcMatch_GetWork()->mode==3) DwcMatch_GetWork()->unk204=A(0xf4)[DwcMatch_GetWork()->count];
        cleanup=1;
        break;
    case 2:
        DwcMatch_SetState(1);
        if(DwcMatch_GetWork()->mode==0 || DwcMatch_GetWork()->mode==1) {DwcMatch_GetWork()->unk17=1;DwcMatch_GetWork()->unk20=DwcMatch_GetWork()->unk1f8;}
        func_0204b034();
        if(DwcMatch_GetWork()->count>1) {
            if(DwcMatch_CheckCommandResult(func_0204ea5c(9,P(0xf4),A(0x24)[0],H(0xa4)[0],&A(0xf4)[DwcMatch_GetWork()->count-1],1))!=0) return;
        }
        break;
    case 3:
        DwcMatch_SetState(1);
        func_0204b034();
        DwcMatch_GetWork()->unk204=0;
        cleanup=1;
        break;
    case 4:
        if(DwcMatch_GetWork()->mode!=2) DwcFriends_SetPresence(2,data_020ff8e4,0);
        {
            int zero = DwcMatch_GetWork()->unk204==0;

            int key;
            char *p=(char *)DwcMatch_GetWork();
            key=DwcFriends_FindFriendIndex(DwcMatch_GetWork()->unk204);
            (*(void (**)(int,int,int,int,int,int))(p+0x45c))(0,0,zero,0,key,DwcMatch_GetWork()->unk460);
        }
        if(DwcMatch_GetWork()->mode==0 || DwcMatch_GetWork()->mode==1) func_0204f20c();
        else {
            if(DwcMatch_GetWork()->unke4!=0) {GsBrowser_FreeBrowser(P(0xe4));DwcMatch_GetWork()->unke4=0;}
            GsNat_FreeNegotiations();
            if(DwcMatch_GetWork()->mode==2) {
                if(DwcMatch_CheckGpResult(func_0204f7ac())!=0) return;
                if(data_0219dbac[0]==1) data_0219dbac[1]=1;
                DwcMatch_SetState(10);
            } else DwcMatch_SetState(1);
            DwcMatch_GetWork()->unk204=0;
        }
        DwcMatch_GetWork()->unk1a1=0;
        break;
    }
    if(cleanup && DwcMatch_GetWork()->mode!=3) func_02068c64(P(0xe4));
}
