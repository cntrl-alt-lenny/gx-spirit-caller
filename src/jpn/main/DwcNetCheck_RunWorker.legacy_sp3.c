#include <nitro/os_sync.h>
#include <runtime/stdio.h>
#include <runtime/string.h>
#include <runtime/string_compare.h>

typedef unsigned char u8;
typedef void *(*Alloc)(const char *, int);
typedef void (*Free)(void *, void *, int);
typedef struct Config { int words[16]; void *(*alloc)(void *, unsigned int); int tail; } Config;
typedef struct { const char *key; char *value; } KeyValue;
typedef struct { char pad[0x1a34]; KeyValue entries[0x20]; } Table;
typedef struct { unsigned long long a,b; unsigned short info; char tail[2]; } Record;
typedef struct { char *url; int mode,size; Alloc alloc; Free free; int flag,timeout; } Params;
extern char *data_0219d910, *data_0219d91c;
extern int data_0219d914,data_0219d918,data_021aa380;
extern Params data_0219d920;
extern Config data_0219d93c;
extern void *gOsThreadInfo[2];
extern char *data_020fe934,*data_020fe47c;
extern char data_020fe9e0[],data_020fe9ec[],data_020fea0c[],data_020fea14[],data_020fea1c[],data_020fea2c[],data_020fe95c[],data_020fea4c[],data_020fea54[],data_020fe978[],data_020fea5c[],data_020fea68[],data_020fea6c[],data_020fea74[],data_020fe994[],data_020fe9a0[],data_020fe9b0[],data_020fe9c0[],data_020fea7c[],data_020fea88[],data_020fea94[];
extern void func_02040208(int *out);
extern int func_0204029c(void);
extern void func_020402ec(void),DwcAuth_FreeResources(void);
extern int func_020404dc(Config *config,void *);
extern int DwcAuth_AppendRequestFields(char *self,const char *in,int flag);
extern int func_02040c48(void *);
extern int DwcHttp_DecodeField(void *self,const char *key,char *buf,unsigned size);
extern char *func_02040d98(Table *table,const char *key);
extern int DwcHttp_ParseResponse(void *self,int flag);
extern int func_020414dc(char *self,const char *);
extern int DwcHttp_AppendFormField(char *self,const char *,const void *src,unsigned size);
extern void DwcHttp_CleanupRequest(char *self);
extern void DwcHttp_StartRequestThread(void *self,int);
extern int func_02041f80(void *),DwcHttp_InitRequest(char *self,Params *params);
extern void DwcNetCheck_SetStatus(int value),DWCi_BM_GetWiFiInfo(Record *rec),
        OS_Sleep(unsigned int delay);
extern int func_020aace8(const char *);
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define P(p,o) (*(char **)((char *)(p)+(o)))
#define CLOSE(n) { DwcHttp_CleanupRequest(data_0219d91c); DwcNetCheck_SetStatus(n); goto cleanup; }
#define STATUS(n) { DwcNetCheck_SetStatus(n); goto cleanup; }
void DwcNetCheck_RunWorker(void) {
    char *url=0;
    int code;
    Alloc alloc=*(Alloc *)(data_0219d910+0x1108);
    Free free=*(Free *)(data_0219d910+0x110c);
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
        data_0219d920.mode=1;
        data_0219d920.size=0x1000;
        data_0219d920.alloc=alloc;
        data_0219d920.timeout=20000;
        data_0219d920.free=free;
        data_0219d920.url=data_020fe934;
        I(data_0219d910,0x1004)=-2;
        if(DwcHttp_InitRequest(data_0219d91c,&data_0219d920)) CLOSE(1)
        if(func_02041f80(data_0219d91c)) CLOSE(1)
        DwcHttp_StartRequestThread(data_0219d91c,OS_GetThreadPriority(gOsThreadInfo[1])-1);
        if(I(data_0219d91c,0x1ba0)) OS_JoinThread(data_0219d91c+0x1b34);
        switch(I(data_0219d91c,0x1020)) {
        case 2: I(data_0219d910,0x1004)=-1;
        default: CLOSE(3)
        case 8: break;
        }
        if(DwcHttp_ParseResponse(data_0219d91c,0)!=1) CLOSE(2)
        code=atol(func_02040d98((Table *)data_0219d91c,data_020fe9e0));
        if(data_021aa380==0x22) STATUS(2)
        if(code!=200) {
            if(code==302) {
            data_0219d918=1;
            if(P(data_0219d910,0x1118)) {
                I(data_0219d910,0x1004)=-6;
                DwcHttp_CleanupRequest(data_0219d91c);
                data_0219d920.url=data_020fe47c;
                data_0219d920.mode=0;
                data_0219d920.size=0x200;
                data_0219d920.alloc=alloc;
                data_0219d920.free=free;
                data_0219d920.timeout=20000;
                if(strcmp((u8 *)data_020fe47c,(u8 *)data_020fe9ec)) data_0219d920.flag=1;
                if(DwcHttp_InitRequest(data_0219d91c,&data_0219d920)) CLOSE(1)
                if(!func_02040c48(info) || !DwcAuth_AppendRequestFields(data_0219d91c,info,1)) CLOSE(8)
                if(DwcHttp_AppendFormField(data_0219d91c,data_020fea0c,data_020fea14,7) ||
            ((s=P(data_0219d910,0x1118)), DwcHttp_AppendFormField(data_0219d91c,data_020fea1c,s,func_020aace8(s)))) CLOSE(8)
                free(data_020fea2c,P(data_0219d910,0x1118),0);
                P(data_0219d910,0x1118)=0;
                if(func_02041f80(data_0219d91c)) CLOSE(1)
                DwcHttp_StartRequestThread(data_0219d91c,OS_GetThreadPriority(gOsThreadInfo[1])-1);
                if(I(data_0219d91c,0x1ba0)) OS_JoinThread(data_0219d91c+0x1b34);
                switch(I(data_0219d91c,0x1020)) {
                case 2: I(data_0219d910,0x1004)=-1;
                default: CLOSE(3)
                case 8: break;
                }
                CLOSE(7)
            }
            s=P(data_0219d91c,0x1a04);
            if(!s) CLOSE(2)
            P(data_0219d910,0x1114)=alloc(data_020fe95c,func_020aace8(s)+1);
            copy=P(data_0219d910,0x1114);
            if(!copy) CLOSE(4)
            strncpy(copy,s,func_020aace8(s));
            } else CLOSE(10)
        }
        DwcHttp_CleanupRequest(data_0219d91c);
        DWCi_BM_GetWiFiInfo(&rec);
        if(rec.a==0) {
            I(data_0219d910,0x1004)=-3;
            *(unsigned short *)&data_0219d93c=0;
            *((char *)&data_0219d93c+0x34)=0;
            data_0219d93c.alloc=*(void *(**)(void *, unsigned int))(data_0219d910+0x1108);
            *(Free *)((char *)&data_0219d93c+0x44)=*(Free *)(data_0219d910+0x110c);
            if(func_020404dc(&data_0219d93c,data_0219d91c)) STATUS(5)
            func_020402ec();
            if(func_0204029c()!=21) {
                if(func_0204029c()==9) I(data_0219d910,0x1004)=-1;
                else {
                    func_02040208(result);
                    if(data_0219d914==1 && (result[0]==-23302 || func_0204029c()==11)) {
                        I(data_0219d910,0x1004)=0;
                        DwcAuth_FreeResources();
                        STATUS(11)
                    }
                    I(data_0219d910,0x1004)=result[0];
                }
                DwcAuth_FreeResources();
                STATUS(6)
            }
            DwcAuth_FreeResources();
        }
        if(code==200) { I(data_0219d910,0x1004)=0; STATUS(11) }
        I(data_0219d910,0x1004)=-4;
        data_0219d920.alloc=alloc;
        data_0219d920.mode=0;
        data_0219d920.free=free;
        data_0219d920.size=0x1000;
        data_0219d920.timeout=40000;
        data_0219d920.url=data_020fe47c;
        if(strcmp((u8 *)data_020fe47c,(u8 *)data_020fe9ec)) data_0219d920.flag=1;
        if(DwcHttp_InitRequest(data_0219d91c,&data_0219d920)) CLOSE(1)
        if(!func_02040c48(info) || !DwcAuth_AppendRequestFields(data_0219d91c,info,1)) CLOSE(8)
        if(DwcHttp_AppendFormField(data_0219d91c,data_020fea0c,data_020fea4c,5) ||
            ((s=P(data_0219d910,0x1114)), DwcHttp_AppendFormField(data_0219d91c,data_020fea54,s,func_020aace8(s)))) CLOSE(8)
        free(data_020fe978,P(data_0219d910,0x1114),0);
        P(data_0219d910,0x1114)=0;
        if(func_02041f80(data_0219d91c)) CLOSE(1)
        DwcHttp_StartRequestThread(data_0219d91c,OS_GetThreadPriority(gOsThreadInfo[1])-1);
        if(I(data_0219d91c,0x1ba0)) OS_JoinThread(data_0219d91c+0x1b34);
        switch(I(data_0219d91c,0x1020)) {
        case 3:
            DwcHttp_CleanupRequest(data_0219d91c);
            if(data_0219d914==1) { I(data_0219d910,0x1004)=0; STATUS(11) }
            STATUS(3)
        case 2: I(data_0219d910,0x1004)=-1;
        default: CLOSE(3)
        case 8: break;
        }
        if(DwcHttp_ParseResponse(data_0219d91c,0)!=1) CLOSE(2)
        code=atol(func_02040d98((Table *)data_0219d91c,data_020fe9e0));
        if(data_021aa380==0x22) CLOSE(2)
        if(code!=200) {
            DwcHttp_CleanupRequest(data_0219d91c);
            if(data_0219d914==1 && code==302) { I(data_0219d910,0x1004)=0; STATUS(11) }
            STATUS(2)
        }
        if(DwcHttp_DecodeField(data_0219d91c,data_020fea5c,tiny,4)<=0) CLOSE(9)
        n=atol(tiny);
        if(data_021aa380==0x22) CLOSE(9)
        if(data_0219d914==1 && n==114) { I(data_0219d910,0x1004)=0; STATUS(11) }
        if(n>=100) CLOSE(6)
        nurl=DwcHttp_DecodeField(data_0219d91c,data_020fea68,0,0);
        if(nurl<=0) CLOSE(9)
        nbody=DwcHttp_DecodeField(data_0219d91c,data_020fea6c,0,0);
        if(nbody<=0) CLOSE(9)
        ndelay=DwcHttp_DecodeField(data_0219d91c,data_020fea74,0,0);
        url=alloc(data_020fe994,nurl+1);
        if(!url) CLOSE(4)
        body=alloc(data_020fe9a0,nbody+1);
        if(!body) CLOSE(4)
        if(ndelay>0) {
            delay=alloc(data_020fe9b0,ndelay+1);
            if(!delay) CLOSE(4)
        }
        n=DwcHttp_DecodeField(data_0219d91c,data_020fea68,url,nurl+1);
        if(n<0) CLOSE(9)
        url[n]=0;
        n=DwcHttp_DecodeField(data_0219d91c,data_020fea6c,body,nbody+1);
        if(n<0) CLOSE(9)
        body[n]=0;
        wait=0;
        if(ndelay>0) {
            n=DwcHttp_DecodeField(data_0219d91c,data_020fea74,delay,ndelay+1);
            if(n<0) CLOSE(9)
            delay[n]=0;
            n=atol(delay);
            if(data_021aa380==0x22) CLOSE(9)
            wait=n*1000;
            if(wait>180000) wait=180000;
        }
        DwcHttp_CleanupRequest(data_0219d91c);
        I(data_0219d910,0x1004)=-5;
        data_0219d920.alloc=alloc;
        data_0219d920.url=url;
        data_0219d920.free=free;
        data_0219d920.mode=0;
        data_0219d920.size=0x1000;
        data_0219d920.timeout=120000;
        if(DwcHttp_InitRequest(data_0219d91c,&data_0219d920)) CLOSE(1)
        if(func_020414dc(data_0219d91c,body)) CLOSE(8)
        if(func_02041f80(data_0219d91c)) CLOSE(1)
        DwcHttp_StartRequestThread(data_0219d91c,OS_GetThreadPriority(gOsThreadInfo[1])-1);
        if(I(data_0219d91c,0x1ba0)) OS_JoinThread(data_0219d91c+0x1b34);
        switch(I(data_0219d91c,0x1020)) {
        case 2: I(data_0219d910,0x1004)=-1;
        default: CLOSE(3)
        case 8: break;
        }
        if(DwcHttp_ParseResponse(data_0219d91c,1)!=1) CLOSE(2)
        s=P(data_0219d91c,0x1a04);
        if(!s) CLOSE(2)
        P(data_0219d910,0x1118)=alloc(data_020fe9c0,func_020aace8(s)+1);
        copy=P(data_0219d910,0x1118);
        if(!copy) CLOSE(4)
        strncpy(copy,s,func_020aace8(s));
        DwcHttp_CleanupRequest(data_0219d91c);
        OS_Sleep(wait);
    }
cleanup:
    if(url) free(data_020fea7c,url,0);
    if(body) free(data_020fea88,body,0);
    if(delay) free(data_020fea94,delay,0);
}
