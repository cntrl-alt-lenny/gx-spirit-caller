typedef struct { int a,b; } Pair;
typedef struct Node Node;
struct Node { int kind; int p4,p8,key; char pad[0x2c]; Node *next; };
typedef struct { char pad[0x100]; int active; char pad104[0x330]; Node *head; } Owner;
typedef struct { int a,b,c; Pair callback; int x14,x18; } Item;
typedef struct { char *s0,*s4,*s8,*sc,*s10,*s14; int f18; char s1c[11],s27[3]; float f2c,f30; char s34[128]; int fb4,fb8,fbc,fc0,fc4; char *sc8; int fcc,fd0,fd4,fd8,fdc,fe0,fe4,fe8,fec; } Src;
typedef struct { int kind,key; char rest[0x1fc]; } Dst;
extern int func_02060358(char **ctx,char *line,int check);
extern int func_020aaf60(unsigned char *s1,unsigned char *s2,int n);
extern void func_0205ff60(int *a0,int a1,int a2);
extern void func_02058560(void *,int,int);
extern int func_02060250(char *,char *,char *,int);
extern int func_020acd0c(const char *s);
/* These thunks receive only r0 here, fewer arguments than their C definitions. */
extern int func_02045364();
extern int func_020ac368();
extern float _d2f(int);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern int func_0205d648(void **pp,int val,int *out);
extern int func_0205d684(char **pp,int key);
extern int func_0205b938(void *,int,int *,int *,int *);
extern int func_02055268(void *self);
extern int func_02059de8(void *,void *,Src *);
extern void *func_02045398(int a);
extern int func_0205ff4c(void *p, char *msg);
extern void func_0205b734(Src *src,Dst *dst);
extern int func_020584b4(Owner **pp,Pair key,int a3,Item *src,int a5);
extern void func_0205bce4(Owner **pp,Item *item);
extern char data_021006a0[],data_021006c8[],data_021006f8[],data_02100714[],data_0210071c[],data_0210072c[],data_02100740[],data_0210074c[],data_02100758[],data_02100764[],data_02100788[],data_021007a4[],data_021007ac[],data_021007ec[],data_021007f4[],data_021007fc[],data_02100804[],data_0210080c[],data_02100814[],data_0210081c[],data_02100824[],data_021008f8[],data_02100900[],data_02100930[],data_02100940[],data_0210094c[],data_02100954[],data_0210095c[],data_02100964[],data_0210096c[],data_02100974[],data_0210097c[];
int func_0205af1c(Owner **pp,Item *item,char *line) {
    int key;
    Owner *o=*pp;
    int found;
    Pair callback;
    char buf[0x40];
    char s0[0x1f],s4[0x15],s8[0x33],sc[0x1f],s10[0x1f],sc8[0x33];


    Node *n;
    int update;
    Dst *dst;
    int result;
    if(func_02060358((char **)pp,line,1)) return 4;
    if(func_020aaf60((unsigned char *)line,(unsigned char *)data_021008f8,4)) {
        func_0205ff60((int *)pp,1,(int)data_02100900);
        func_02058560(pp,3,1); return 3;
    }
    if(!func_02060250(line,data_021006c8,buf,0x40)) {
        func_0205ff60((int *)pp,1,(int)data_02100900);
        func_02058560(pp,3,1); return 3;
    }
    key=func_020acd0c(buf);
    if(key<=0) func_020a6c60(data_02100930,data_02100940,0,0x15a);
    func_0205d648((void **)pp,key,&found);
    Src src={0};
    char s14[0x4c];
    src.s0=s0; src.s4=s4; src.s8=s8; src.sc=sc; src.s10=s10; src.s14=s14; src.sc8=sc8;
    if(!func_02060250(line,data_02100714,src.s0,0x1f)) src.s0[0]=0;
    if(!func_02060250(line,data_0210071c,src.s4,0x15)) src.s4[0]=0;
    if(!func_02060250(line,data_0210072c,src.s8,0x33)) src.s8[0]=0;
    if(!func_02060250(line,data_02100740,src.sc,0x1f)) src.sc[0]=0;
    if(!func_02060250(line,data_0210074c,src.s10,0x1f)) src.s10[0]=0;
    if(!func_02060250(line,data_021007ac,buf,0x40)) src.f18=-1;
    else src.f18=func_020acd0c(buf);
    if(!func_02060250(line,data_02100758,src.s14,0x4c)) src.s14[0]=0;
    if(!func_02060250(line,data_02100764,src.s1c,11)) src.s1c[0]=0;
    if(!func_02060250(line,data_02100788,src.s27,3)) src.s27[0]=0;
    if(!func_02060250(line,data_0210094c,buf,0x40)) src.f2c=0;
    else src.f2c=_d2f(func_020ac368(buf));
    if(!func_02060250(line,data_02100954,buf,0x40)) src.f30=0;
    else src.f30=_d2f(func_020ac368(buf));
    if(!func_02060250(line,data_0210095c,src.s34,0x80)) src.s34[0]=0;
    if(!func_02060250(line,data_021006f8,buf,0x40)) { src.fb4=0; src.fb8=0; src.fbc=0; }
    else {
        result=func_0205b938(pp,func_020acd0c(buf),&src.fb4,&src.fb8,&src.fbc);
        if(result) return result;
    }
    if(!func_02060250(line,data_021007a4,buf,0x40)) src.fc0=0x502;
    else if(buf[0]=='0') src.fc0=0x500;
    else if(buf[0]=='1') src.fc0=0x501;
    else src.fc0=0x502;
    if(!func_02060250(line,data_02100964,buf,0x40)) src.fc4=-1;
    else src.fc4=func_020acd0c(buf);
    if(!func_02060250(line,data_021007ec,src.sc8,0x33)) src.sc8[0]=0;
    if(!func_02060250(line,data_021007f4,buf,0x40)) src.fcc=0;
    else src.fcc=func_020acd0c(buf);
    if(!func_02060250(line,data_021007fc,buf,0x40)) src.fd0=0;
    else src.fd0=func_020acd0c(buf);
    if(!func_02060250(line,data_02100804,buf,0x40)) src.fd4=0;
    else src.fd4=func_020acd0c(buf);
    if(!func_02060250(line,data_0210080c,buf,0x40)) src.fd8=0;
    else src.fd8=func_020acd0c(buf);
    if(!func_02060250(line,data_02100814,buf,0x40)) src.fdc=0;
    else src.fdc=func_020acd0c(buf);
    if(!func_02060250(line,data_0210081c,buf,0x40)) src.fe0=0;
    else src.fe0=func_020acd0c(buf);
    if(!func_02060250(line,data_02100824,buf,0x40)) src.fe4=0;
    else src.fe4=func_020acd0c(buf);
    if(!func_02060250(line,data_0210096c,buf,0x40)) src.fe8=0;
    else src.fe8=func_020acd0c(buf);
    if(!func_02060250(line,data_02100974,buf,0x40)) src.fec=0;
    else src.fec=func_020acd0c(buf);
    if(!func_02060250(line,data_0210097c,buf,0x40)) {
        func_0205ff60((int *)pp,1,(int)data_02100900);
        func_02058560(pp,3,1); return 3;
    }
    n=o->head; update=o->active;
    for(;n;n=n->next) {
        if(n->key==key && n->kind==0x65) {
            if(!found) found=func_0205d684((char **)pp,key);
            n->kind=0x66; update=1;
        }
    }
    if(!found && o->active) found=func_0205d684((char **)pp,key);
    if(update) {
        func_02045364(((Item *)found)->x18);
        ((Item *)found)->x18=0;
        ((Item *)found)->x18=func_02055268(buf);
    }
    if(o->active) func_02059de8(pp,(void *)found,&src);
    callback=item->callback;
    if(callback.a) {
        dst=func_02045398(0x204);
        if(!dst) { func_0205ff4c(pp,data_021006a0); return 1; }
        func_0205b734(&src,dst);
        dst->kind=0; dst->key=key;
        result=func_020584b4(pp,callback,(int)dst,item,0);
        if(result) return result;
    }
    func_0205bce4(pp,item);
    return 0;
}







