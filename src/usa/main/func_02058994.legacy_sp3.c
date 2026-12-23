typedef struct { int a,b; } Pair;
typedef struct Owner Owner;
typedef struct Src Src;
typedef struct Item Item;
typedef struct T_0205d688 T_0205d688;
extern int func_02045398(int a);
extern void func_020547f4(int a0,int a1,int a2);
extern int func_020584b4(Owner **pp,Pair key,int a3,Src *src,int a5);
extern void func_02058560(void *,int,int);
extern int func_0205907c(char **,char *);
extern int func_02059318(char **,char *);
extern void func_0205bce4(Owner **pp,Item *item);
extern void func_0205d614(T_0205d688 **p,int a1);
extern int func_0205d684(char **pp,int key);
extern int func_0205ff4c(void *p, char *msg);
extern void func_0205ff60(int *a0,int a1,int a2);
extern int func_02060250(char *,char *,char *,int);
extern int func_02060358(char **ctx,char *line,int check);
extern void func_0206043c(char *dst,char *src,int n);
extern void *func_020a72e0(void *dst, int value, int size);
extern int func_020a734c(unsigned char *p0,unsigned char *p1,int count);
extern int func_020a9698(char *,char *,...);
extern int func_020aace8(const char *s);
extern int func_020aaf60(unsigned char *s1,unsigned char *s2,int n);
extern unsigned char *func_020aafd0(unsigned char *haystack,const unsigned char *needle);
extern int func_020acd0c(const char *s);
extern char data_021002e0[],data_021002e8[],data_021002f0[],data_021002f8[];
extern char data_02100328[],data_02100334[],data_0210033c[],data_02100348[];
extern char data_02100378[],data_02100384[],data_0210038c[],data_02100398[];
extern char data_021003a8[],data_021003b0[],data_021003b8[],data_021003c8[];
extern char data_021003fc[],data_02100404[],data_02100424[];
#define I(p,o) (*(int *)((p)+(o)))
#define ERROR(code,msg) { func_0205ff60((int *)ctx,code,(int)msg); func_02058560(ctx,3,1); return 3; }
int func_02058994(char **ctx,char *entry,char *line) {
    char *st=*ctx;
    char *obj;
    int result;
    struct { Pair key;
    unsigned char digest[0x21];
    char name[0x15];
    char buf[0x200];
    char fallback[0x50]; } work;
    char *text;
    if(func_02060358(ctx,line,0)) {
        if(I(st,0x418)==0x106 && I(st,0x1a0)!=0) {
            func_0205d614((T_0205d688 **)ctx,I(st,0x1a0));
            I(st,0x19c)=0;
            I(st,0x1a0)=0;
        } else if(I(st,0x418)==0x201) {
            if(func_02060250(line,data_021002e0,work.buf,0x200))
                I(st,0x1a0)=func_020acd0c(work.buf);
        }
        if(func_020aafd0((unsigned char *)line,(unsigned char *)data_021002e8)) {
            func_0205ff60((int *)ctx,I(st,0x418),(int)st);
            func_02058560(ctx,4,1); return 4;
        }
        func_0205ff60((int *)ctx,I(st,0x418),(int)st);
        func_02058560(ctx,4,0); return 4;
    }
    obj=*(char **)(entry+4);
    switch(I(entry,0x14)) {
    case 1:
        if(func_020aaf60((unsigned char *)line,(unsigned char *)data_021002f0,5)) ERROR(1,data_021002f8)
        if(!func_02060250(line,data_02100328,obj,0x80)) ERROR(1,data_021002f8)
        if(I(obj,0x304)) {
            result=func_0205907c(ctx,obj);
            if(result) return result;
            I(entry,0x14)=3;
        } else {
            result=func_02059318(ctx,obj);
            if(result) return result;
            I(entry,0x14)=2;
        }
        break;
    case 3:
        if(func_020aaf60((unsigned char *)line,(unsigned char *)data_02100334,5)) ERROR(1,data_021002f8)
        if(!func_02060250(line,data_0210033c,work.buf,0x200)) ERROR(1,data_02100348)
        I(st,0x19c)=func_020acd0c(work.buf);
        if(!func_02060250(line,data_02100378,work.buf,0x200)) ERROR(1,data_02100348)
        I(st,0x1a0)=func_020acd0c(work.buf);
        result=func_02059318(ctx,obj);
        if(result) return result;
        I(entry,0x14)=2;
        break;
    case 2:
        if(func_020aaf60((unsigned char *)line,(unsigned char *)data_02100384,5)) ERROR(1,data_021002f8)
        if(!func_02060250(line,data_0210038c,work.buf,0x200)) ERROR(1,data_02100348)
        I(st,0x198)=func_020acd0c(work.buf);
        if(!func_02060250(line,data_0210033c,work.buf,0x200)) ERROR(1,data_02100348)
        I(st,0x19c)=func_020acd0c(work.buf);
        if(!func_02060250(line,data_02100378,work.buf,0x200)) ERROR(1,data_02100348)
        I(st,0x1a0)=func_020acd0c(work.buf);
        if(!func_02060250(line,data_02100398,work.name,0x15)) work.name[0]=0;
        if(!func_02060250(line,data_021003a8,st+0x474,0x19)) st[0x474]=0;
        if(obj[0xc2]) text=obj+0xc2;
        else if(st[0x12f]) text=st+0x12f;
        else {
            func_020a9698(work.fallback,data_021003b0,st+0x110,st+0x144);
            text=work.fallback;
        }
        func_020a9698(work.buf,data_021003b8,obj+0xa1,data_021003c8,text,obj,obj+0x80,obj+0xa1);
        result=func_020aace8(work.buf);
        func_020547f4((int)work.buf,result,(int)work.digest);
        if(!func_02060250(line,data_021003fc,work.buf,0x200)) ERROR(1,data_02100348)
        if(func_020a734c(work.digest,(unsigned char *)work.buf,0x20)) ERROR(0x108,data_02100404)
        if(I(st,0x100)) {
            int *p=(int *)func_0205d684(ctx,I(st,0x1a0));
            p[0]=I(st,0x1a0);
            p[1]=I(st,0x19c);
        }
        I(st,0x1d8)=3;
        work.key=*(Pair *)(entry+0xc);
        if(work.key.a) {
            obj=(char *)func_02045398(0x20);
            if(!obj) {
                func_0205ff4c(ctx,data_02100424);
                return 1;
            }
            func_020a72e0(obj,0,0x20);
            I(obj,4)=I(st,0x1a0);
            I(obj,0)=0;
            func_0206043c(obj+8,work.name,0x15);
            result=func_020584b4((Owner **)ctx,work.key,(int)obj,(Src *)entry,0);
            if(result) return result;
        }
        func_0205bce4((Owner **)ctx,(Item *)entry);
        break;
    }
    return 0;
}



