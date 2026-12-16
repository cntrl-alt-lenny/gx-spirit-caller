typedef unsigned char u8;
typedef void *(*Alloc)(const char *, int);
typedef void (*Free)(void *, void *, int);
typedef struct Config { int words[16]; void *(*alloc)(void *, unsigned int); int tail; } Config;
typedef struct { const char *key; char *value; } KeyValue;
typedef struct { char pad[0x1a34]; KeyValue entries[0x20]; } Table;
typedef struct { unsigned long long a,b; unsigned short info; char tail[2]; } Record;
typedef struct { char *url; int mode,size; Alloc alloc; Free free; int flag,timeout; } Params;
extern char *data_0219d9f0, *data_0219d9fc;
extern int data_0219d9f4,data_0219d9f8,data_021aa460;
extern Params data_0219da00;
extern Config data_0219da1c;
extern void *data_021a63d0[2];
extern char *data_020fea14,*data_020fe55c;
extern char data_020feac0[],data_020feacc[],data_020feaec[],data_020feaf4[],data_020feafc[],data_020feb0c[],data_020fea3c[],data_020feb2c[],data_020feb34[],data_020fea58[],data_020feb3c[],data_020feb48[],data_020feb4c[],data_020feb54[],data_020fea74[],data_020fea80[],data_020fea90[],data_020feaa0[],data_020feb5c[],data_020feb68[],data_020feb74[];
extern void func_02040258(int *out);
extern int func_020402ec(void);
extern void func_0204033c(void),func_0204037c(void);
extern int func_0204052c(Config *,void *);
extern int func_0204068c(char *,const char *,int);
/* The original caller consumes r0, although the recovered C callee is void. */
extern int func_02040c98(void *);
extern int func_02040d94(void *,const char *,char *,unsigned);
extern char *func_02040de8(Table *,const char *);
extern int func_02040e3c(void *,int);
extern int func_0204152c(char *,const char *);
extern int func_020415c8(char *,const char *,const void *,unsigned);
extern void func_020418ac(char *);
extern void func_02041f04(void *,int);
extern int func_02041fd0(void *),func_02042068(char *,Params *);
extern void func_02042190(int),func_02044610(Record *),func_02091768(unsigned int);
extern int func_02091814(void *);
extern void func_02091af4(char *);
extern int func_020aaddc(const char *);
extern char *func_020aaec0(char *,const char *,unsigned);
extern int func_020aaf40(const u8 *,const u8 *);
extern int func_020ace00(const char *);
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
#define CLOSE(n) { func_020418ac(data_0219d9fc); func_02042190(n); goto cleanup; }
#define STATUS(n) { func_02042190(n); goto cleanup; }
void func_020421d8(void) {
    char *url=0;
    int code;
    Alloc alloc=*(Alloc *)(data_0219d9f0+0x1108);
    Free free=*(Free *)(data_0219d9f0+0x110c);
    char *body=0;
    char *s;
    int nurl;
    int nbody;
    char *delay=0;
    int ndelay;
    int n;
    int wait;
    char *copy;
    char tiny[4];
    Record rec;
    int result[0x71];
    char info[0x94];
    for (;;) {
        data_0219da00.mode=1;
        data_0219da00.size=0x1000;
        data_0219da00.alloc=alloc;
        data_0219da00.timeout=20000;
        data_0219da00.free=free;
        data_0219da00.url=data_020fea14;
        I(data_0219d9f0,0x1004)=-2;
        if(func_02042068(data_0219d9fc,&data_0219da00)) CLOSE(1)
        if(func_02041fd0(data_0219d9fc)) CLOSE(1)
        func_02041f04(data_0219d9fc,func_02091814(data_021a63d0[1])-1);
        if(I(data_0219d9fc,0x1ba0)) func_02091af4(data_0219d9fc+0x1b34);
        switch(I(data_0219d9fc,0x1020)) {
        case 2: I(data_0219d9f0,0x1004)=-1;
        default: CLOSE(3)
        case 8: break;
        }
        if(func_02040e3c(data_0219d9fc,0)!=1) CLOSE(2)
        code=func_020ace00(func_02040de8((Table *)data_0219d9fc,data_020feac0));
        if(data_021aa460==0x22) STATUS(2)
        if(code!=200) {
            if(code==302) {
            data_0219d9f8=1;
            if(P(data_0219d9f0,0x1118)) {
                I(data_0219d9f0,0x1004)=-6;
                func_020418ac(data_0219d9fc);
                data_0219da00.url=data_020fe55c;
                data_0219da00.mode=0;
                data_0219da00.size=0x200;
                data_0219da00.alloc=alloc;
                data_0219da00.free=free;
                data_0219da00.timeout=20000;
                if(func_020aaf40((u8 *)data_020fe55c,(u8 *)data_020feacc)) data_0219da00.flag=1;
                if(func_02042068(data_0219d9fc,&data_0219da00)) CLOSE(1)
                if(!func_02040c98(info) || !func_0204068c(data_0219d9fc,info,1)) CLOSE(8)
                if(func_020415c8(data_0219d9fc,data_020feaec,data_020feaf4,7) ||
            ((s=P(data_0219d9f0,0x1118)), func_020415c8(data_0219d9fc,data_020feafc,s,func_020aaddc(s)))) CLOSE(8)
                free(data_020feb0c,P(data_0219d9f0,0x1118),0);
                P(data_0219d9f0,0x1118)=0;
                if(func_02041fd0(data_0219d9fc)) CLOSE(1)
                func_02041f04(data_0219d9fc,func_02091814(data_021a63d0[1])-1);
                if(I(data_0219d9fc,0x1ba0)) func_02091af4(data_0219d9fc+0x1b34);
                switch(I(data_0219d9fc,0x1020)) {
                case 2: I(data_0219d9f0,0x1004)=-1;
                default: CLOSE(3)
                case 8: break;
                }
                CLOSE(7)
            }
            s=P(data_0219d9fc,0x1a04);
            if(!s) CLOSE(2)
            P(data_0219d9f0,0x1114)=alloc(data_020fea3c,func_020aaddc(s)+1);
            copy=P(data_0219d9f0,0x1114);
            if(!copy) CLOSE(4)
            func_020aaec0(copy,s,func_020aaddc(s));
            } else CLOSE(10)
        }
        func_020418ac(data_0219d9fc);
        func_02044610(&rec);
        if(rec.a==0) {
            I(data_0219d9f0,0x1004)=-3;
            *(unsigned short *)&data_0219da1c=0;
            *((char *)&data_0219da1c+0x34)=0;
            data_0219da1c.alloc=*(void *(**)(void *, unsigned int))(data_0219d9f0+0x1108);
            *(Free *)((char *)&data_0219da1c+0x44)=*(Free *)(data_0219d9f0+0x110c);
            if(func_0204052c(&data_0219da1c,data_0219d9fc)) STATUS(5)
            func_0204033c();
            if(func_020402ec()!=21) {
                if(func_020402ec()==9) I(data_0219d9f0,0x1004)=-1;
                else {
                    func_02040258(result);
                    if(data_0219d9f4==1 && (result[0]==-23302 || func_020402ec()==11)) {
                        I(data_0219d9f0,0x1004)=0;
                        func_0204037c();
                        STATUS(11)
                    }
                    I(data_0219d9f0,0x1004)=result[0];
                }
                func_0204037c();
                STATUS(6)
            }
            func_0204037c();
        }
        if(code==200) { I(data_0219d9f0,0x1004)=0; STATUS(11) }
        I(data_0219d9f0,0x1004)=-4;
        data_0219da00.alloc=alloc;
        data_0219da00.mode=0;
        data_0219da00.free=free;
        data_0219da00.size=0x1000;
        data_0219da00.timeout=40000;
        data_0219da00.url=data_020fe55c;
        if(func_020aaf40((u8 *)data_020fe55c,(u8 *)data_020feacc)) data_0219da00.flag=1;
        if(func_02042068(data_0219d9fc,&data_0219da00)) CLOSE(1)
        if(!func_02040c98(info) || !func_0204068c(data_0219d9fc,info,1)) CLOSE(8)
        if(func_020415c8(data_0219d9fc,data_020feaec,data_020feb2c,5) ||
            ((s=P(data_0219d9f0,0x1114)), func_020415c8(data_0219d9fc,data_020feb34,s,func_020aaddc(s)))) CLOSE(8)
        free(data_020fea58,P(data_0219d9f0,0x1114),0);
        P(data_0219d9f0,0x1114)=0;
        if(func_02041fd0(data_0219d9fc)) CLOSE(1)
        func_02041f04(data_0219d9fc,func_02091814(data_021a63d0[1])-1);
        if(I(data_0219d9fc,0x1ba0)) func_02091af4(data_0219d9fc+0x1b34);
        switch(I(data_0219d9fc,0x1020)) {
        case 3:
            func_020418ac(data_0219d9fc);
            if(data_0219d9f4==1) { I(data_0219d9f0,0x1004)=0; STATUS(11) }
            STATUS(3)
        case 2: I(data_0219d9f0,0x1004)=-1;
        default: CLOSE(3)
        case 8: break;
        }
        if(func_02040e3c(data_0219d9fc,0)!=1) CLOSE(2)
        code=func_020ace00(func_02040de8((Table *)data_0219d9fc,data_020feac0));
        if(data_021aa460==0x22) CLOSE(2)
        if(code!=200) {
            func_020418ac(data_0219d9fc);
            if(data_0219d9f4==1 && code==302) { I(data_0219d9f0,0x1004)=0; STATUS(11) }
            STATUS(2)
        }
        if(func_02040d94(data_0219d9fc,data_020feb3c,tiny,4)<=0) CLOSE(9)
        n=func_020ace00(tiny);
        if(data_021aa460==0x22) CLOSE(9)
        if(data_0219d9f4==1 && n==114) { I(data_0219d9f0,0x1004)=0; STATUS(11) }
        if(n>=100) CLOSE(6)
        nurl=func_02040d94(data_0219d9fc,data_020feb48,0,0);
        if(nurl<=0) CLOSE(9)
        nbody=func_02040d94(data_0219d9fc,data_020feb4c,0,0);
        if(nbody<=0) CLOSE(9)
        ndelay=func_02040d94(data_0219d9fc,data_020feb54,0,0);
        url=alloc(data_020fea74,nurl+1);
        if(!url) CLOSE(4)
        body=alloc(data_020fea80,nbody+1);
        if(!body) CLOSE(4)
        if(ndelay>0) {
            delay=alloc(data_020fea90,ndelay+1);
            if(!delay) CLOSE(4)
        }
        n=func_02040d94(data_0219d9fc,data_020feb48,url,nurl+1);
        if(n<0) CLOSE(9)
        url[n]=0;
        n=func_02040d94(data_0219d9fc,data_020feb4c,body,nbody+1);
        if(n<0) CLOSE(9)
        body[n]=0;
        wait=0;
        if(ndelay>0) {
            n=func_02040d94(data_0219d9fc,data_020feb54,delay,ndelay+1);
            if(n<0) CLOSE(9)
            delay[n]=0;
            n=func_020ace00(delay);
            if(data_021aa460==0x22) CLOSE(9)
            wait=n*1000;
            if(wait>180000) wait=180000;
        }
        func_020418ac(data_0219d9fc);
        I(data_0219d9f0,0x1004)=-5;
        data_0219da00.alloc=alloc;
        data_0219da00.url=url;
        data_0219da00.free=free;
        data_0219da00.mode=0;
        data_0219da00.size=0x1000;
        data_0219da00.timeout=120000;
        if(func_02042068(data_0219d9fc,&data_0219da00)) CLOSE(1)
        if(func_0204152c(data_0219d9fc,body)) CLOSE(8)
        if(func_02041fd0(data_0219d9fc)) CLOSE(1)
        func_02041f04(data_0219d9fc,func_02091814(data_021a63d0[1])-1);
        if(I(data_0219d9fc,0x1ba0)) func_02091af4(data_0219d9fc+0x1b34);
        switch(I(data_0219d9fc,0x1020)) {
        case 2: I(data_0219d9f0,0x1004)=-1;
        default: CLOSE(3)
        case 8: break;
        }
        if(func_02040e3c(data_0219d9fc,1)!=1) CLOSE(2)
        s=P(data_0219d9fc,0x1a04);
        if(!s) CLOSE(2)
        P(data_0219d9f0,0x1118)=alloc(data_020feaa0,func_020aaddc(s)+1);
        copy=P(data_0219d9f0,0x1118);
        if(!copy) CLOSE(4)
        func_020aaec0(copy,s,func_020aaddc(s));
        func_020418ac(data_0219d9fc);
        func_02091768(wait);
    }
cleanup:
    if(url) free(data_020feb5c,url,0);
    if(body) free(data_020feb68,body,0);
    if(delay) free(data_020feb74,delay,0);
}
