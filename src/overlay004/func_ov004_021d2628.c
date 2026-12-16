typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { int scale, mode, unused[2]; void *entry; } Record;
typedef struct { unsigned int a,b,c; } triple_020822a0_t;
typedef struct { unsigned int a,b,c; } triple_020822c8_t;
struct Mtx33 { int v[9]; };
struct Obj;
typedef struct { char pad[0xd6]; u16 a[6],b[6]; } Map;
extern Record data_ov004_02211490[];
extern char data_02104f4c[];
typedef struct {
 int frame;
 char pad4[0x50]; int state;
 char pad58[0x3c10]; int count;
 char pad3c6c[8]; int low, high;
 char pad3c7c[0x10]; int flag;
 char pad3c90[0x15c8]; u16 anim0[128];
 u16 anim1[128];
 char pad5458[0x156]; u16 idle0[6]; u16 idle1[6];
 char pad55c6[0x9ca]; Record record;
} State;
extern char data_ov004_0220b500[];
typedef struct { char pad[0xfc]; u32 flags; } Flags;
extern Flags data_021a18b8;
extern short data_020bef80[];
extern triple_020822a0_t data_ov004_02200e00;
extern triple_020822c8_t data_ov004_02200df4;
extern char data_021a1974[];
extern struct Obj data_ov004_02211548;
extern int func_ov004_021d2550(void);
extern void func_ov004_021ca0a4(Record *self,int a,int x,int y,void *p,int index);
extern int func_02037208(int a,int b,int c,int d);
typedef struct { int f0, f4; short next, f0a; } Node;
extern Node *func_02005dac(int which, int slot_i);
extern void func_020944a4(int unused0,int unused1,int unused2);
extern void *func_0202c9b0(void);
extern int func_0202cdf8(void);
extern void func_ov004_021d03ec(int a);
extern void MTX_Identity33_(struct Mtx33 *mtx);
extern void MI_Copy36B(const void *pSrc,void *pDest);
extern void func_020822a0(const triple_020822a0_t *src);
extern void func_020822c8(const triple_020822c8_t *src);
extern void func_020822f0(void);
extern void func_02084aec(struct Obj *o);
extern int func_0208e1cc(void);
extern int func_0208e014(void);
extern int func_0201d014(void);
extern int func_02021c28(void);

int func_ov004_021d2628(void) {
    State *s = (State *)data_ov004_0220b500;
    int touch, x, n, value;

    int rec;
    triple_020822a0_t a;
    triple_020822c8_t b;
    struct Mtx33 m;
    struct { u16 attr0,attr1,attr2; } obj;
    int first, second, phase, row, col, offset;
    u16 tile;
    touch=func_ov004_021d2550();
    rec=(int)data_ov004_02211490;
    func_ov004_021ca0a4((Record *)rec,2,8,9,(void *)2,13);
    func_ov004_021ca0a4((Record *)rec,2,10,10,(void *)2,14);
    {
    x=113;
    n=*(int *)(data_02104f4c+0xa60);
    if(n>9999999)n=9999999;
    func_ov004_021ca0a4(&s->record,2,x,9,(void *)2,25);
    x-=14;
    do {
        func_ov004_021ca0a4(&s->record,2,x,9,(void *)2,n%10+15);
        n/=10;
        x-=11;
    }while(n>0);
    }
    {
    value=s->high;
    if(s->low<=value)value=s->low;
    if(value==128)func_02037208(95,-1,0,1);
    if(value>=128)value=128;
    if(value>1) {
        int y=value*90/128;
        int size=((s->count+10)*1024+65536)/128;
        *(u32 *)&obj=0x80702000 | (y&255);
        obj.attr2=0x2c00 | size;
        func_020944a4((int)&obj,(int)func_02005dac(2,0),6);
    }
    func_ov004_021ca0a4(&s->record,2,224,164,(void *)1,touch);
    if(func_0202c9b0()!=0) {
        int alpha=4096;
        if(s->state==15) {
            int limit=s->high;
            if(s->low<=limit)limit=s->low;
            alpha=limit-64;
            if(alpha<0)alpha=-alpha;
            if(alpha>32)alpha=32;
            alpha=data_020bef80[((alpha<<9)>>4)*2];
        }
        func_ov004_021d03ec(alpha);
        a=data_ov004_02200e00;
        b=data_ov004_02200df4;
        MTX_Identity33_(&m);
        MI_Copy36B(&m,data_021a1974);
        data_021a18b8.flags&=~0xa4u;
        func_020822a0(&a);
        func_020822c8(&b);
        func_020822f0();
        func_02084aec(&data_ov004_02211548);
        if(func_0202cdf8()!=0) {
            func_ov004_021ca0a4(&s->record,2,227,0,0,(s->flag==1)+2);
        }
    } else {
        u16 *p=(u16 *)func_0208e1cc();
        int t=(func_0201d014()*4+1)|0x5000;
        p[30]=t;
        p[31]=t+1;
        p[62]=t+2;
        p[63]=t+3;
    }
    }
    first=0;
    {
    phase=(s->frame/20)%12;
    second=0;
    if(phase>=3 && phase<6)first=phase-2;
    if(phase>=9 && phase<12)second=phase-8;
    }
    for(row=0;row<4;row++) {
        offset=row*32;
        for(col=0;col<4;col++) {
            if(first)tile=s->anim0[(first-1)*4+offset+col];
            else tile=s->idle0[offset+col];
            ((Map *)((u16 *)func_0208e014()+offset))->a[col]=tile;
            if(second)tile=s->anim1[(second-1)*4+offset+col];
            else tile=s->idle1[offset+col];
            ((Map *)((u16 *)func_0208e014()+offset))->b[col]=tile;
        }
    }
    return func_02021c28();
}
