#include <nitro/os_time.h>

extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern int DwcFriends_SetPresence(int id, char *, char *);
extern int DwcFriends_FindFriendIndex(int key);
extern int DwcMatch_CheckGpResult(int);
extern void func_0204b0a8(void);
extern int func_0204b0d0(int);
extern void func_0204bb5c(int id, int kind);
extern void func_0204bf00(void);
extern int func_0204cf7c(int, int, int);
extern int DwcMatch_CheckCommandResult(int);
extern int DwcMatch_SendMatchCommand(unsigned char type, void *, int, int, const int *values,
        int count);
extern void func_0204f280(void);
extern int func_0204f820(void);
extern void GsNat_FreeNegotiations(void);
typedef struct Mgr Mgr;
extern void GsReport_ReportStateChange(Mgr *);
extern void func_02068cd8(char *);
typedef struct F02068f54 F02068f54;
extern void GsBrowser_FreeBrowser(F02068f54 *self);
extern char data_020ff9c4[];
extern unsigned char data_0219dc8c[];
#define B(o) (*(unsigned char *)((char *)DwcMatch_GetWork()+(o)))
#define W(o) (*(int *)((char *)DwcMatch_GetWork()+(o)))
#define P(o) (*(void **)((char *)DwcMatch_GetWork()+(o)))
#define A(o) ((int *)((char *)DwcMatch_GetWork()+(o)))
#define H(o) ((unsigned short *)((char *)DwcMatch_GetWork()+(o)))
#define C(o) ((unsigned char *)DwcMatch_GetWork()+(o))

void func_0204c40c(unsigned int action) {
    int values[5];
    int count = 3;
    int cleanup = 0;
    int i;
    switch (action) {
    case 0:
        if (B(0x1a4) < B(0xd)-1) {
            DwcMatch_SetState(13);
            values[0] = A(0xf4)[B(0x1a4)+1];
            values[1] = B(0x1a4)+1;
            values[2] = C(0x2d0)[B(0x1a4)+1];
            values[3] = A(0x24)[B(0x1a4)+1];
            values[4] = H(0xa4)[B(0x1a4)+1];
            count = 5;
        } else {
            B(0x17)=0;
            W(0x20)=0;
            GsReport_ReportStateChange(P(0x10));
            if (B(0x15)==0) DwcMatch_SetState(3);
            else if (B(0x15)==1) DwcMatch_SetState(4);
            else DwcMatch_SetState(10);
            B(0x1a4)=0;
            if (B(0x15)==2 || B(0xd)==B(0x16)) {
                if (B(0x15)==2) W(0x20c)=A(0xf4)[B(0xd)];
                else {W(0x20c)=0; W(0xf4)=W(0x200);}
                DwcMatch_SetState(16);
                W(0x1d4)=0;
                for(i=1;i<=B(0xd);i++) func_0204bb5c(C(0x2d0)[i],2);
            } else {
                values[0]=0;
                values[1]=B(0xd);
                values[2]=C(0x2d0)[B(0xd)];
                if(B(0x15)==0) {
                    char *p;
                    long long t;
                    W(0xe8)=2;
                    p=DwcMatch_GetWork();
                    t=OS_GetTick();
                    *(int *)(p+0xec)=(int)t;
                    *(int *)(p+0xf0)=(int)(t>>32);
                } else if(B(0x15)==1) {
                    func_0204cf7c(1,0,0);
                    if(B(0x1a6)==0 && B(0xd)>=2) {
                        if(W(0x1dc)!=(func_0204b0d0(0)&~(1<<C(0x2d0)[B(0xd)]))) {
                            func_0204bf00();
                            break;
                        }
                    }
                }
            }
            if(B(0x15)!=2) cleanup=1;
        }
        if(W(0x1a0)!=16) {
            if (DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(8,((void **)((char *)DwcMatch_GetWork()+0xf4))[B(0xd)],A(0x24)[B(0xd)],H(0xa4)[B(0xd)],values,count))!=0) return;
            B(0x3cd)=0;
        }
        break;
    case 1:
        DwcMatch_SetState(1);
        if(B(0x15)==3) W(0x20c)=A(0xf4)[B(0xd)];
        cleanup=1;
        break;
    case 2:
        DwcMatch_SetState(1);
        if(B(0x15)==0 || B(0x15)==1) {B(0x17)=1;W(0x20)=W(0x200);}
        func_0204b0a8();
        if(B(0xd)>1) {
            if(DwcMatch_CheckCommandResult(DwcMatch_SendMatchCommand(9,P(0xf4),A(0x24)[0],H(0xa4)[0],&A(0xf4)[B(0xd)-1],1))!=0) return;
        }
        break;
    case 3:
        DwcMatch_SetState(1);
        func_0204b0a8();
        W(0x20c)=0;
        cleanup=1;
        break;
    case 4:
        if(B(0x15)!=2) DwcFriends_SetPresence(2,data_020ff9c4,0);
        {
            int zero = W(0x20c)==0;

            int key;
            char *p=DwcMatch_GetWork();
            key=DwcFriends_FindFriendIndex(W(0x20c));
            (*(void (**)(int,int,int,int,int,int))(p+0x464))(0,0,zero,0,key,W(0x468));
        }
        if(B(0x15)==0 || B(0x15)==1) func_0204f280();
        else {
            if(W(0xe4)!=0) {GsBrowser_FreeBrowser(P(0xe4));W(0xe4)=0;}
            GsNat_FreeNegotiations();
            if(B(0x15)==2) {
                if(DwcMatch_CheckGpResult(func_0204f820())!=0) return;
                if(data_0219dc8c[0]==1) data_0219dc8c[1]=1;
                DwcMatch_SetState(10);
            } else DwcMatch_SetState(1);
            W(0x20c)=0;
        }
        B(0x1a9)=0;
        break;
    }
    if(cleanup && B(0x15)!=3) func_02068cd8(P(0xe4));
}



