#include "../game/match_record.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct Mgr Mgr;
extern int func_02046948(void);
extern void func_0204b034(void);
extern void func_02049868(int);
extern int func_020490ac(int);
extern int func_02046ad0(int);
extern int func_0204b0c0(int,int);
extern int func_0204b20c(int);
extern int func_0204b5b8(int,int,int);
extern void func_0204bd18(void);
extern int func_0204bdcc(void);
extern void func_0204be8c(void);
extern void func_0204bed0(int);
extern int func_0204bfd8(void);
extern int func_0204c310(int *,u32);
extern void func_0204c398(unsigned int);
extern int func_0204c9fc(void);
extern int func_0204cae0(int);
extern int func_0204cbac(int);
extern void *func_0204cdc8(int);
extern int func_0204ce1c(void *);
extern int func_0204cf08(int,int,int);
/* The original consumes the dispatch targets' return in r0. */
extern int func_0204d3c4(int);
extern void func_0204d3f4(u32,u32 *);
extern int func_0204d440(int,int,int);
extern int func_0204d600(int,int,int,int,int);
/* This caller passes the full result of func_0204d600 in r0, without
 * the narrowing implied by the callee's current unsigned-char definition. */
extern int func_0204ea5c(int,void *,int,int,const int *,int);
extern int func_0204ecdc(int,u32,void *);
extern int func_0204f034(int);
extern int func_0204a93c(int);
extern int func_0204aa80(int);
extern void func_0204ffe0(int,int);
extern int func_0206249c(void *);
extern int func_020624bc(int *);
extern void func_02065714(int);
extern void func_02067368(Mgr *);
/* Thunk's preserved r0 is consumed by this caller. */
extern void *func_02068c54(void *,int);
extern long long OS_GetTick(void);
extern u64 _ll_udiv(u64,u64);
typedef struct { u8 kind, count; u16 port; u32 addr; int active; } Info;
extern void func_0204991c(int,int,Info *,Info *);
extern void *data_0219dba4;
typedef struct { char pad[0x24]; int arr24[32]; u16 arra4[40]; int entries[48]; } Entries;
#define W(p,o) (*(int *)((char *)(p)+(o)))
#define U(p,o) (*(u32 *)((char *)(p)+(o)))
#define P(p,o) (*(void **)((char *)(p)+(o)))
#define B(p,o) (*(u8 *)((char *)(p)+(o)))
#define Q(p,o) (*(long long *)((char *)(p)+(o)))
#define DISPATCH(x) func_0204d3c4(x)
int func_0204d908(int a, void *b, int c, int d, int *e, int f) {
    int values[64];
    int id;
    struct { u8 kind, count; u16 port; u32 addr; } packet;

    int n = 0;
    int i, v, index;
    u16 half;
    u8 byte;
    void *p;
    MatchRecord *q;
    if (func_0204987c() == 0 || func_0204987c()->state == 0) return 1;
    if (func_02046948() == 5 && func_0204987c()->state == 1 && (int)b == func_0204987c()->unkf4[0]) func_0204b034();
    switch (a) {
    case 1: case 11:
        if (func_0204987c()->mode != 0) { c=e[1]; d=(u16)e[2]; }
        f=func_0204d600((int)b,c,d,e[0],a==11);
        if (f==2) {
            func_0204987c()->unk1d4=0;
            if (DISPATCH(func_0204d440((int)b,c,d))) return 0;
            if (func_0204987c()->mode==2 && func_0204987c()->unk464!=0) {
                p=func_0204987c(); v=func_020490ac((int)b);
                ((void (*)(int,int))P(p,0x464))(v,func_0204987c()->unk468);
            }
            values[0]=func_0204987c()->unk14;
            for(n=1;n<=func_0204987c()->unk14;n++) values[n]=func_0204987c()->unkf4[n];
            values[n++]=func_0204987c()->unk1c;
            values[n++]=func_0204987c()->unk1a;

            func_02049868(11);
        } else if(f==3) {
            if(func_0204987c()->unk16!=0) {
                p=func_0204987c();
                if(B(p,0x14)==func_0204987c()->unk16 && func_0204987c()->mode==2) { values[0]=16; n=1; }
            }
        }
        if(f!=255 && DISPATCH(func_0204ea5c(f,b,c,d,values,n))) return 0;
        break;
    case 2:
        if(func_0204987c()->state!=4 || (int)b!=func_0204987c()->unk1fc) break;
        func_0204987c()->unk200=0;
        func_0204987c()->unk19f=0;
        func_0204987c()->unk1c0=0;
        func_0204987c()->unk1b4=0;
        func_0204987c()->unk24[0]=*(e+e[0]+1);
        func_0204987c()->unka4[0]=*(e+e[0]+2);
        func_0204987c()->unk1b0=*(e+e[0]+1);
        func_0204987c()->unk1ac=*(e+e[0]+2);
        if(func_0204987c()->mode==1) {
            if(func_0204c310(e+1,e[0])) {
                if(func_0204987c()->count!=0) func_0204d3f4((u32)b,(u32 *)e);
            } else {
                if(DISPATCH((int)func_0204cdc8((int)b))) return 0;
                if(DISPATCH(func_0204cf08(0,0,(int)b))) return 0;
                break;
            }
        }
        if(func_0204987c()->mode==0) {
            if(func_0204987c()->count!=0) {
                func_0204d3f4((u32)b,(u32 *)e);
                if(DISPATCH(func_0204c9fc())) return 0;
            }
            func_02049868(6);
            if(func_0204a93c(func_0204ecdc(0,0,func_02068c54(P(func_0204987c(),0xe4),0)))) return 0;
        } else {
            func_02049868(5);
            if(func_0204aa80(func_0204f034((int)b))) return 0;
        }
        break;
    case 3:
        if(func_0204987c()->state!=4 || (int)b!=func_0204987c()->unk1fc) break;
        if(f>0 && e[0]==16) { func_0204ffe0(13,0); return 0; }
        return func_0204ce1c(P(func_0204987c(),0x1fc));
    case 4:
        if(func_0204987c()->state!=4 || (int)b!=func_0204987c()->unk1fc) break;
        p=func_0204987c(); Q(p,0x1c4)=OS_GetTick();
        if((func_0204987c()->unk200!=0 && func_0204987c()->unk19f<16) || func_0204987c()->mode==3) {
            func_0204987c()->unk1b4=1;
            p=func_0204987c(); Q(p,0x1b8)=OS_GetTick();
            if(func_0204987c()->mode!=3) func_0204987c()->unk19f++;
        } else {
            func_0204987c()->unk200=0; func_0204987c()->unk19f=0;
            if(func_0204987c()->mode==0) {
                func_02049868(3); func_0204987c()->unke8=1;
                p=func_0204987c(); Q(p,0xec)=OS_GetTick();
            } else if(func_0204987c()->mode==1) func_0204cf08(1,0,0);
        }
        break;
    case 5:
        if(func_0204987c()->unk17==0 || (int)b!=func_0204987c()->unk20) break;
        if(func_0204987c()->mode==2 && func_0204987c()->count==1 && (int)b==func_0204987c()->unkf4[1]) func_020624bc(P(func_0204987c()->unk4,0));
        if(func_0204cbac((int)b)==0) return 0;
        break;
    case 6:
        f=e[0]; n=(u16)e[1];
        if(func_0204987c()->state==1) func_02049868(6);
        else {
            if(func_0204987c()->state!=6 && func_0204987c()->state!=11) break;
            if((int)b!=func_0204987c()->unk20) break;
        }
        func_0204987c()->unk3c4=255;
        p=func_0204987c();
        if((int)b!=((Entries *)p)->entries[func_0204987c()->count+1]) {
            p=func_0204987c(); ((Entries *)p)->entries[func_0204987c()->count+1]=(int)b;
        }
        packet.addr=f; packet.port=((n>>8)&255)|((n<<8)&0xff00);
        func_0204987c()->unk18c=1;
        v=func_0206249c(P(func_0204987c()->unk4,0));
        func_0204991c(0,v,(Info *)&packet,(Info *)((char *)func_0204987c()+0x18c));
        p=func_0204987c(); W(p,0x184)=0; W(p,0x188)=0;
        break;
    case 7:
        if(func_0204987c()->state!=1 || (int)b!=func_0204987c()->unkf4[0]) break;
        id=e[0]; byte=e[1]&255;
        if(func_0204987c()->mode==1 && func_0204987c()->unk19e==0) {
            values[0]=func_0204b20c(id);
            if(DISPATCH(func_0204ea5c(32,b,c,d,values,1))) return 0;
        }
        p=func_0204987c(); ((Entries *)p)->entries[func_0204987c()->unk14+1]=id;
        p=func_0204987c(); B((char *)p+(func_0204987c()->unk14+1),0x2c8)=byte;
        func_02067368(func_0204987c()->unk10);
        if(func_0204987c()->unk464) {
            p=func_0204987c(); v=func_020490ac(id);
            ((void (*)(int,int))P(p,0x464))(v,func_0204987c()->unk468);
        }
        break;
    case 8: {
        int flags;
        int slot;
        if(func_0204987c()->state!=1 || (int)b!=func_0204987c()->unkf4[0]) break;
        id=e[0];
        if(id==0) {
            index=e[1]; v=e[2]; B(index+(u32)func_0204987c(),0x2c8)=v;
            p=func_0204987c(); ((Entries *)p)->entries[index]=func_0204987c()->unk1f8;
            func_0204c398(3); break;
        }
        flags=e[2]&255; slot=e[1];
        if(id==func_0204987c()->unkf4[slot] && slot==func_0204987c()->count-1) {
            p=func_0204987c(); q=func_0204987c();
            if(DISPATCH(func_0204ea5c(9,b,W(p,0x24),q->unka4[0],&id,1))) return 0;
            break;
        }
        func_0204987c()->unkf4[slot]=id;
        B(slot+(u32)func_0204987c(),0x2c8)=flags;
        func_0204987c()->unk24[slot]=e[3];
        func_0204987c()->unka4[slot]=e[4];
        func_0204987c()->unk1b0=e[3]; func_0204987c()->unk1ac=e[4];
        func_02049868(5);
        if(func_0204aa80(func_0204f034(id))) return 0;
        func_0204987c()->unk1c0=0; func_0204987c()->unk1b4=0;
        break;
    }
    case 9:
        if(func_0204987c()->state!=13) break;
        p=func_0204987c();
        if(e[0]!=((Entries *)p)->entries[func_0204987c()->unk19c+1]) break;
        func_0204987c()->unk19c++;
        func_0204c398(0); break;
    case 10:
        if(func_0204987c()->state!=1 && func_0204987c()->state!=18) break;
        if(func_0204987c()->mode==0 || func_0204c310(e+1,e[0])) {
            func_0204987c()->unk200=e[1]; func_0204987c()->unk19f=0;
        } else func_0204987c()->unk200=0;
        if(func_0204987c()->count!=0) func_020624bc(P(func_0204987c()->unk4,0));
        else if(func_0204bdcc()) return 0;
        break;
    case 12:
        if((int)b!=func_0204987c()->unkf4[0]) break;
        if(func_0204987c()->mode==0 || func_0204987c()->mode==1) {
            if(func_0204cae0((int)b)==0) return 0;
        } else if(func_0204987c()->mode==3) {
            P(func_0204987c(),0x204)=b; func_0204bd18(); func_0204bed0(0);
        }
        break;
    case 13: case 14: case 15:
        if(func_0204b5b8((int)b,a,e[0])==0) return 0;
        break;
    case 16:
        if((int)b!=func_0204987c()->unkf4[0]) return 1;
        for(i=0;i<f;i++) { v=func_0204b0c0(e[i],0); if(v!=255) func_02046ad0(v); }
        break;
    case 17:
        p=data_0219dba4;
        if(p!=0 && B(p,0)!=0 && _ll_udiv((u64)(OS_GetTick()-Q(p,0x10))<<6,0x82ea)>=U(p,4)) values[0]=1;
        else values[0]=0;
        if(DISPATCH(func_0204ea5c(18,b,c,d,values,1))) return 0;
        break;
    case 18:
        if(func_0204987c()->state!=19) break;
        v=func_0204b0c0((int)b,0);
        if(v==255) break;
        p=data_0219dba4; n=1<<v; W(p,8)|=1<<v;
        if(e[0]!=0) W(data_0219dba4,12)|=n;
        break;
    case 19:
        func_0204ffe0(12,0); return 0;
    case 32:
        if(func_0204987c()->mode!=1 || func_0204987c()->unk19e!=0) break;
        for(i=1;i<=func_0204987c()->count;i++) {
            if((int)b!=func_0204987c()->unkf4[i]) continue;
            if(e[0]==0) {
                if(func_0204987c()->state==11 || func_0204987c()->state==12) { if(DISPATCH(func_0204bfd8())) return 0; }
                if(func_0204987c()->unk194!=0) { func_02065714(func_0204987c()->unk194); func_0204987c()->unk194=0; }
                func_0204be8c();
            } else {
                p=func_0204987c(); v=func_0204b0c0((int)b,0); W(p,0x1d4)|=1<<v;
            }
            break;
        }
        break;
    case 65: break;
    case 64:
        for(i=1;i<=func_0204987c()->count;i++) {
            if((int)b==func_0204987c()->unkf4[i]) {
                if(DISPATCH(func_0204ea5c(65,b,c,d,0,0))) return 0;
                break;
            }
        }
        break;
    }
    return 1;
}
