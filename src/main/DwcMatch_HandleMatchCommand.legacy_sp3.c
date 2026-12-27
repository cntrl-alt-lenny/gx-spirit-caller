#include <nitro/os_time.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct Mgr Mgr;
extern void *DwcMatch_GetWork(void);
extern int func_020469b4(void);
extern void func_0204b0a8(void);
extern void DwcMatch_SetState(int state);
extern int DwcFriends_FindFriendIndex(int key);
extern int func_02046b3c(int key);
extern int func_0204b134(int in,int flag);
extern int func_0204b280(int target);
extern int func_0204b62c(int,int,int);
extern void func_0204bd8c(void);
extern int func_0204be40(void);
extern void func_0204bf00(void);
extern void func_0204bf44(int action);
extern int func_0204c04c(void);
extern int func_0204c384(int *,u32);
extern void func_0204c40c(unsigned int action);
extern int func_0204ca70(void);
extern int func_0204cb54(int);
extern int func_0204cc20(int);
extern void *func_0204ce3c(int);
extern int func_0204ce90(void *);
extern int func_0204cf7c(int,int,int);
/* The original consumes the dispatch targets' return in r0. */
extern int DwcMatch_CheckCommandResult(int);
extern void func_0204d468(u32,u32 *);
extern int func_0204d4b4(int,int,int);
extern int func_0204d674(int,int,int,int,int);
/* This caller passes the full result of func_0204d674 in r0, without
 * the narrowing implied by the callee's current unsigned-char definition. */
extern int DwcMatch_SendMatchCommand(int type,void *,int,int,const int *values,int count);
extern int func_0204ed50(int mode,u32 value,void *item);
extern int DwcMatch_QueryServers(int);
extern int func_0204a9b0(int code);
extern int DwcMatch_CheckBrowserResult(int code);
extern void DwcMatch_Fail(int kind,int detail);
extern int func_02062510(void *);
extern void Gt2_CloseAllConnections(int *);
extern void GsNat_CancelNegotiation(int);
extern void GsReport_ReportStateChange(Mgr *);
/* Thunk's preserved r0 is consumed by this caller. */
extern void *GsBrowser_GetServer(void *,int);
extern u64 _ll_udiv(u64,u64);
typedef struct { u8 kind, count; u16 port; u32 addr; int active; } Info;
extern void DwcMatch_HandleNatResult(int code,int,Info *info,Info *self);
extern void *data_0219dc84;
typedef struct { char pad[0x24]; int arr24[32]; u16 arra4[40]; int entries[48]; } Entries;
#define W(p,o) (*(int *)((char *)(p)+(o)))
#define U(p,o) (*(u32 *)((char *)(p)+(o)))
#define P(p,o) (*(void **)((char *)(p)+(o)))
#define B(p,o) (*(u8 *)((char *)(p)+(o)))
#define H(p,o) (*(u16 *)((char *)(p)+(o)))
#define Q(p,o) (*(long long *)((char *)(p)+(o)))
#define DISPATCH(x) DwcMatch_CheckCommandResult(x)
int DwcMatch_HandleMatchCommand(int a, void *b, int c, int d, int *e, int f) {
    int values[64];
    int id;
    struct { u8 kind, count; u16 port; u32 addr; } packet;

    int n = 0;
    int i, v, index;
    u16 half;
    u8 byte;
    void *p;
    void *q;
    if (DwcMatch_GetWork() == 0 || W(DwcMatch_GetWork(),0x1a0) == 0) return 1;
    if (func_020469b4() == 5 && W(DwcMatch_GetWork(),0x1a0) == 1 && (int)b == W(DwcMatch_GetWork(),0xf4)) func_0204b0a8();
    switch (a) {
    case 1: case 11:
        if (B(DwcMatch_GetWork(),0x15) != 0) { c=e[1]; d=(u16)e[2]; }
        f=func_0204d674((int)b,c,d,e[0],a==11);
        if (f==2) {
            W(DwcMatch_GetWork(),0x1dc)=0;
            if (DISPATCH(func_0204d4b4((int)b,c,d))) return 0;
            if (B(DwcMatch_GetWork(),0x15)==2 && P(DwcMatch_GetWork(),0x46c)!=0) {
                p=DwcMatch_GetWork(); v=DwcFriends_FindFriendIndex((int)b);
                ((void (*)(int,int))P(p,0x46c))(v,W(DwcMatch_GetWork(),0x470));
            }
            values[0]=B(DwcMatch_GetWork(),0x14);
            for(n=1;n<=B(DwcMatch_GetWork(),0x14);n++) values[n]=((Entries *)DwcMatch_GetWork())->entries[n];
            values[n++]=W(DwcMatch_GetWork(),0x1c);
            values[n++]=H(DwcMatch_GetWork(),0x1a);

            DwcMatch_SetState(11);
        } else if(f==3) {
            if(B(DwcMatch_GetWork(),0x16)!=0) {
                p=DwcMatch_GetWork();
                if(B(p,0x14)==B(DwcMatch_GetWork(),0x16) && B(DwcMatch_GetWork(),0x15)==2) { values[0]=16; n=1; }
            }
        }
        if(f!=255 && DISPATCH(DwcMatch_SendMatchCommand(f,b,c,d,values,n))) return 0;
        break;
    case 2:
        if(W(DwcMatch_GetWork(),0x1a0)!=4 || (int)b!=W(DwcMatch_GetWork(),0x204)) break;
        W(DwcMatch_GetWork(),0x208)=0;
        B(DwcMatch_GetWork(),0x1a7)=0;
        W(DwcMatch_GetWork(),0x1c8)=0;
        W(DwcMatch_GetWork(),0x1bc)=0;
        W(DwcMatch_GetWork(),0x24)=*(e+e[0]+1);
        H(DwcMatch_GetWork(),0xa4)=*(e+e[0]+2);
        W(DwcMatch_GetWork(),0x1b8)=*(e+e[0]+1);
        H(DwcMatch_GetWork(),0x1b4)=*(e+e[0]+2);
        if(B(DwcMatch_GetWork(),0x15)==1) {
            if(func_0204c384(e+1,e[0])) {
                if(B(DwcMatch_GetWork(),0xd)!=0) func_0204d468((u32)b,(u32 *)e);
            } else {
                if(DISPATCH((int)func_0204ce3c((int)b))) return 0;
                if(DISPATCH(func_0204cf7c(0,0,(int)b))) return 0;
                break;
            }
        }
        if(B(DwcMatch_GetWork(),0x15)==0) {
            if(B(DwcMatch_GetWork(),0xd)!=0) {
                func_0204d468((u32)b,(u32 *)e);
                if(DISPATCH(func_0204ca70())) return 0;
            }
            DwcMatch_SetState(6);
            if(func_0204a9b0(func_0204ed50(0,0,GsBrowser_GetServer(P(DwcMatch_GetWork(),0xe4),0)))) return 0;
        } else {
            DwcMatch_SetState(5);
            if(DwcMatch_CheckBrowserResult(DwcMatch_QueryServers((int)b))) return 0;
        }
        break;
    case 3:
        if(W(DwcMatch_GetWork(),0x1a0)!=4 || (int)b!=W(DwcMatch_GetWork(),0x204)) break;
        if(f>0 && e[0]==16) { DwcMatch_Fail(13,0); return 0; }
        return func_0204ce90(P(DwcMatch_GetWork(),0x204));
    case 4:
        if(W(DwcMatch_GetWork(),0x1a0)!=4 || (int)b!=W(DwcMatch_GetWork(),0x204)) break;
        p=DwcMatch_GetWork(); Q(p,0x1cc)=OS_GetTick();
        if((W(DwcMatch_GetWork(),0x208)!=0 && B(DwcMatch_GetWork(),0x1a7)<16) || B(DwcMatch_GetWork(),0x15)==3) {
            W(DwcMatch_GetWork(),0x1bc)=1;
            p=DwcMatch_GetWork(); Q(p,0x1c0)=OS_GetTick();
            if(B(DwcMatch_GetWork(),0x15)!=3) B(DwcMatch_GetWork(),0x1a7)++;
        } else {
            W(DwcMatch_GetWork(),0x208)=0; B(DwcMatch_GetWork(),0x1a7)=0;
            if(B(DwcMatch_GetWork(),0x15)==0) {
                DwcMatch_SetState(3); W(DwcMatch_GetWork(),0xe8)=1;
                p=DwcMatch_GetWork(); Q(p,0xec)=OS_GetTick();
            } else if(B(DwcMatch_GetWork(),0x15)==1) func_0204cf7c(1,0,0);
        }
        break;
    case 5:
        if(B(DwcMatch_GetWork(),0x17)==0 || (int)b!=W(DwcMatch_GetWork(),0x20)) break;
        if(B(DwcMatch_GetWork(),0x15)==2 && B(DwcMatch_GetWork(),0xd)==1 && (int)b==W(DwcMatch_GetWork(),0xf8)) Gt2_CloseAllConnections(P(P(DwcMatch_GetWork(),4),0));
        if(func_0204cc20((int)b)==0) return 0;
        break;
    case 6:
        f=e[0]; n=(u16)e[1];
        if(W(DwcMatch_GetWork(),0x1a0)==1) DwcMatch_SetState(6);
        else {
            if(W(DwcMatch_GetWork(),0x1a0)!=6 && W(DwcMatch_GetWork(),0x1a0)!=11) break;
            if((int)b!=W(DwcMatch_GetWork(),0x20)) break;
        }
        B(DwcMatch_GetWork(),0x3cc)=255;
        p=DwcMatch_GetWork();
        if((int)b!=((Entries *)p)->entries[B(DwcMatch_GetWork(),0xd)+1]) {
            p=DwcMatch_GetWork(); ((Entries *)p)->entries[B(DwcMatch_GetWork(),0xd)+1]=(int)b;
        }
        packet.addr=f; packet.port=((n>>8)&255)|((n<<8)&0xff00);
        B(DwcMatch_GetWork(),0x194)=1;
        v=func_02062510(P(P(DwcMatch_GetWork(),4),0));
        DwcMatch_HandleNatResult(0,v,(Info *)&packet,(Info *)((char *)DwcMatch_GetWork()+0x194));
        p=DwcMatch_GetWork(); W(p,0x18c)=0; W(p,0x190)=0;
        break;
    case 7:
        if(W(DwcMatch_GetWork(),0x1a0)!=1 || (int)b!=W(DwcMatch_GetWork(),0xf4)) break;
        id=e[0]; byte=e[1]&255;
        if(B(DwcMatch_GetWork(),0x15)==1 && B(DwcMatch_GetWork(),0x1a6)==0) {
            values[0]=func_0204b280(id);
            if(DISPATCH(DwcMatch_SendMatchCommand(32,b,c,d,values,1))) return 0;
        }
        p=DwcMatch_GetWork(); ((Entries *)p)->entries[B(DwcMatch_GetWork(),0x14)+1]=id;
        p=DwcMatch_GetWork(); B((char *)p+(B(DwcMatch_GetWork(),0x14)+1),0x2d0)=byte;
        GsReport_ReportStateChange(P(DwcMatch_GetWork(),0x10));
        if(P(DwcMatch_GetWork(),0x46c)) {
            p=DwcMatch_GetWork(); v=DwcFriends_FindFriendIndex(id);
            ((void (*)(int,int))P(p,0x46c))(v,W(DwcMatch_GetWork(),0x470));
        }
        break;
    case 8: {
        int flags;
        int slot;
        if(W(DwcMatch_GetWork(),0x1a0)!=1 || (int)b!=W(DwcMatch_GetWork(),0xf4)) break;
        id=e[0];
        if(id==0) {
            index=e[1]; v=e[2]; B(index+(u32)DwcMatch_GetWork(),0x2d0)=v;
            p=DwcMatch_GetWork(); ((Entries *)p)->entries[index]=W(DwcMatch_GetWork(),0x200);
            func_0204c40c(3); break;
        }
        flags=e[2]&255; slot=e[1];
        if(id==((Entries *)DwcMatch_GetWork())->entries[slot] && slot==B(DwcMatch_GetWork(),0xd)-1) {
            p=DwcMatch_GetWork(); q=DwcMatch_GetWork();
            if(DISPATCH(DwcMatch_SendMatchCommand(9,b,W(p,0x24),H(q,0xa4),&id,1))) return 0;
            break;
        }
        ((Entries *)DwcMatch_GetWork())->entries[slot]=id;
        B(slot+(u32)DwcMatch_GetWork(),0x2d0)=flags;
        ((Entries *)DwcMatch_GetWork())->arr24[slot]=e[3];
        ((Entries *)DwcMatch_GetWork())->arra4[slot]=e[4];
        W(DwcMatch_GetWork(),0x1b8)=e[3]; H(DwcMatch_GetWork(),0x1b4)=e[4];
        DwcMatch_SetState(5);
        if(DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(id))) return 0;
        W(DwcMatch_GetWork(),0x1c8)=0; W(DwcMatch_GetWork(),0x1bc)=0;
        break;
    }
    case 9:
        if(W(DwcMatch_GetWork(),0x1a0)!=13) break;
        p=DwcMatch_GetWork();
        if(e[0]!=((Entries *)p)->entries[B(DwcMatch_GetWork(),0x1a4)+1]) break;
        B(DwcMatch_GetWork(),0x1a4)++;
        func_0204c40c(0); break;
    case 10:
        if(W(DwcMatch_GetWork(),0x1a0)!=1 && W(DwcMatch_GetWork(),0x1a0)!=18) break;
        if(B(DwcMatch_GetWork(),0x15)==0 || func_0204c384(e+1,e[0])) {
            W(DwcMatch_GetWork(),0x208)=e[1]; B(DwcMatch_GetWork(),0x1a7)=0;
        } else W(DwcMatch_GetWork(),0x208)=0;
        if(B(DwcMatch_GetWork(),0xd)!=0) Gt2_CloseAllConnections(P(P(DwcMatch_GetWork(),4),0));
        else if(func_0204be40()) return 0;
        break;
    case 12:
        if((int)b!=W(DwcMatch_GetWork(),0xf4)) break;
        if(B(DwcMatch_GetWork(),0x15)==0 || B(DwcMatch_GetWork(),0x15)==1) {
            if(func_0204cb54((int)b)==0) return 0;
        } else if(B(DwcMatch_GetWork(),0x15)==3) {
            P(DwcMatch_GetWork(),0x20c)=b; func_0204bd8c(); func_0204bf44(0);
        }
        break;
    case 13: case 14: case 15:
        if(func_0204b62c((int)b,a,e[0])==0) return 0;
        break;
    case 16:
        if((int)b!=W(DwcMatch_GetWork(),0xf4)) return 1;
        for(i=0;i<f;i++) { v=func_0204b134(e[i],0); if(v!=255) func_02046b3c(v); }
        break;
    case 17:
        p=data_0219dc84;
        if(p!=0 && B(p,0)!=0 && _ll_udiv((u64)(OS_GetTick()-Q(p,0x10))<<6,0x82ea)>=U(p,4)) values[0]=1;
        else values[0]=0;
        if(DISPATCH(DwcMatch_SendMatchCommand(18,b,c,d,values,1))) return 0;
        break;
    case 18:
        if(W(DwcMatch_GetWork(),0x1a0)!=19) break;
        v=func_0204b134((int)b,0);
        if(v==255) break;
        p=data_0219dc84; n=1<<v; W(p,8)|=1<<v;
        if(e[0]!=0) W(data_0219dc84,12)|=n;
        break;
    case 19:
        DwcMatch_Fail(12,0); return 0;
    case 32:
        if(B(DwcMatch_GetWork(),0x15)!=1 || B(DwcMatch_GetWork(),0x1a6)!=0) break;
        for(i=1;i<=B(DwcMatch_GetWork(),0xd);i++) {
            if((int)b!=((Entries *)DwcMatch_GetWork())->entries[i]) continue;
            if(e[0]==0) {
                if(W(DwcMatch_GetWork(),0x1a0)==11 || W(DwcMatch_GetWork(),0x1a0)==12) { if(DISPATCH(func_0204c04c())) return 0; }
                if(W(DwcMatch_GetWork(),0x19c)!=0) { GsNat_CancelNegotiation(W(DwcMatch_GetWork(),0x19c)); W(DwcMatch_GetWork(),0x19c)=0; }
                func_0204bf00();
            } else {
                p=DwcMatch_GetWork(); v=func_0204b134((int)b,0); W(p,0x1dc)|=1<<v;
            }
            break;
        }
        break;
    case 65: break;
    case 64:
        for(i=1;i<=B(DwcMatch_GetWork(),0xd);i++) {
            if((int)b==((Entries *)DwcMatch_GetWork())->entries[i]) {
                if(DISPATCH(DwcMatch_SendMatchCommand(65,b,c,d,0,0))) return 0;
                break;
            }
        }
        break;
    }
    return 1;
}
