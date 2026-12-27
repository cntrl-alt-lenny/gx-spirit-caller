#include <runtime/stdio.h>
#include <runtime/string_compare.h>

typedef struct { int a,b; } Pair;
typedef struct Node Node;
struct Node { int kind; int p4,p8,key; char pad[0x2c]; Node *next; };
typedef struct { char pad[0x100]; int active; char pad104[0x330]; Node *head; } Owner;
typedef struct { int a,b,c; Pair callback; int x14; char *x18; } Item;
typedef struct { char *s0,*s4,*s8,*sc,*s10,*s14; int f18; char s1c[11],s27[3]; float f2c,f30; char s34[128]; int fb4,fb8,fbc,fc0,fc4; char *sc8; int fcc,fd0,fd4,fd8,fdc,fe0,fe4,fe8,fec; } Src;
typedef struct { int kind,key; char rest[0x1fc]; } Dst;
extern int func_020603cc(char **ctx,char *line,int check);
extern void Gpi_SetError(int *context,int error,int message);
extern void Gpi_QueueError(void *context,int,int kind);
extern int Gpi_CopyCommandValue(char *line,char *key,char *out,int size);
extern void GsMem_Free(void *block);
extern double func_020ac45c(const char *str);
extern float _d2f(double);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern int func_0205d6bc(void **pp,int val,Item **out);
extern void *func_0205d6f8(char **pp,int key);
extern int func_0205b9ac(void *,int,int *,int *,int *);
extern char *Gs_DuplicateString(void *self);
extern int func_02059e5c(void *ctx,void *,Src *src);
extern void *GsMem_Alloc(int size);
extern void Gpi_SetErrorString(void *context, char *message);
extern void func_0205b7a8(Src *src,Dst *dst);
extern int Gpi_QueueCallback(Owner **pp,Pair key,int a3,Item *src,int a5);
extern void func_0205bd58(Owner **pp,Item *item);
extern char data_02100780[],data_021007a8[],data_021007d8[],data_021007f4[],data_021007fc[],data_0210080c[],data_02100820[],data_0210082c[],data_02100838[],data_02100844[],data_02100868[],data_02100884[],data_0210088c[],data_021008cc[],data_021008d4[],data_021008dc[],data_021008e4[],data_021008ec[],data_021008f4[],data_021008fc[],data_02100904[],data_021009d8[],data_021009e0[],data_02100a10[],data_02100a20[],data_02100a2c[],data_02100a34[],data_02100a3c[],data_02100a44[],data_02100a4c[],data_02100a54[],data_02100a5c[];
int Gpi_HandleProfileReply(Owner **pp,Item *item,char *line) {
    int key;
    Owner *o=*pp;
    Item *found;
    Pair callback;
    char buf[0x40];
    char s0[0x1f],s4[0x15],s8[0x33],sc[0x1f],s10[0x1f],sc8[0x33];


    Node *n;
    int update;
    Dst *dst;
    int result;
    if(func_020603cc((char **)pp,line,1)) return 4;
    if(strncmp((unsigned char *)line,(unsigned char *)data_021009d8,4)) {
        Gpi_SetError((int *)pp,1,(int)data_021009e0);
        Gpi_QueueError(pp,3,1); return 3;
    }
    if(!Gpi_CopyCommandValue(line,data_021007a8,buf,0x40)) {
        Gpi_SetError((int *)pp,1,(int)data_021009e0);
        Gpi_QueueError(pp,3,1); return 3;
    }
    key=atol(buf);
    if(key<=0) Assert_Fail(data_02100a10,data_02100a20,0,0x15a);
    func_0205d6bc((void **)pp,key,&found);
    Src src={0};
    char s14[0x4c];
    src.s0=s0; src.s4=s4; src.s8=s8; src.sc=sc; src.s10=s10; src.s14=s14; src.sc8=sc8;
    if(!Gpi_CopyCommandValue(line,data_021007f4,src.s0,0x1f)) src.s0[0]=0;
    if(!Gpi_CopyCommandValue(line,data_021007fc,src.s4,0x15)) src.s4[0]=0;
    if(!Gpi_CopyCommandValue(line,data_0210080c,src.s8,0x33)) src.s8[0]=0;
    if(!Gpi_CopyCommandValue(line,data_02100820,src.sc,0x1f)) src.sc[0]=0;
    if(!Gpi_CopyCommandValue(line,data_0210082c,src.s10,0x1f)) src.s10[0]=0;
    if(!Gpi_CopyCommandValue(line,data_0210088c,buf,0x40)) src.f18=-1;
    else src.f18=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_02100838,src.s14,0x4c)) src.s14[0]=0;
    if(!Gpi_CopyCommandValue(line,data_02100844,src.s1c,11)) src.s1c[0]=0;
    if(!Gpi_CopyCommandValue(line,data_02100868,src.s27,3)) src.s27[0]=0;
    if(!Gpi_CopyCommandValue(line,data_02100a2c,buf,0x40)) src.f2c=0;
    else src.f2c=_d2f(func_020ac45c(buf));
    if(!Gpi_CopyCommandValue(line,data_02100a34,buf,0x40)) src.f30=0;
    else src.f30=_d2f(func_020ac45c(buf));
    if(!Gpi_CopyCommandValue(line,data_02100a3c,src.s34,0x80)) src.s34[0]=0;
    if(!Gpi_CopyCommandValue(line,data_021007d8,buf,0x40)) { src.fb4=0; src.fb8=0; src.fbc=0; }
    else {
        result=func_0205b9ac(pp,atol(buf),&src.fb4,&src.fb8,&src.fbc);
        if(result) return result;
    }
    if(!Gpi_CopyCommandValue(line,data_02100884,buf,0x40)) src.fc0=0x502;
    else if(buf[0]=='0') src.fc0=0x500;
    else if(buf[0]=='1') src.fc0=0x501;
    else src.fc0=0x502;
    if(!Gpi_CopyCommandValue(line,data_02100a44,buf,0x40)) src.fc4=-1;
    else src.fc4=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_021008cc,src.sc8,0x33)) src.sc8[0]=0;
    if(!Gpi_CopyCommandValue(line,data_021008d4,buf,0x40)) src.fcc=0;
    else src.fcc=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_021008dc,buf,0x40)) src.fd0=0;
    else src.fd0=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_021008e4,buf,0x40)) src.fd4=0;
    else src.fd4=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_021008ec,buf,0x40)) src.fd8=0;
    else src.fd8=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_021008f4,buf,0x40)) src.fdc=0;
    else src.fdc=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_021008fc,buf,0x40)) src.fe0=0;
    else src.fe0=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_02100904,buf,0x40)) src.fe4=0;
    else src.fe4=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_02100a4c,buf,0x40)) src.fe8=0;
    else src.fe8=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_02100a54,buf,0x40)) src.fec=0;
    else src.fec=atol(buf);
    if(!Gpi_CopyCommandValue(line,data_02100a5c,buf,0x40)) {
        Gpi_SetError((int *)pp,1,(int)data_021009e0);
        Gpi_QueueError(pp,3,1); return 3;
    }
    n=o->head; update=o->active;
    for(;n;n=n->next) {
        if(n->key==key && n->kind==0x65) {
            if(!found) found=func_0205d6f8((char **)pp,key);
            n->kind=0x66; update=1;
        }
    }
    if(!found && o->active) found=func_0205d6f8((char **)pp,key);
    if(update) {
        GsMem_Free(found->x18);
        found->x18=0;
        found->x18=Gs_DuplicateString(buf);
    }
    if(o->active) func_02059e5c(pp,found,&src);
    callback=item->callback;
    if(callback.a) {
        dst=GsMem_Alloc(0x204);
        if(!dst) { Gpi_SetErrorString(pp,data_02100780); return 1; }
        func_0205b7a8(&src,dst);
        dst->kind=0; dst->key=key;
        result=Gpi_QueueCallback(pp,callback,(int)dst,item,0);
        if(result) return result;
    }
    func_0205bd58(pp,item);
    return 0;
}







