typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { int unused; unsigned int mode; int unk8, top, cursor, count, unk18, selected; u8 choices[64]; int current; } Menu;
typedef struct { void *resource; char pad4[8]; int size; u16 tile,pad12; unsigned short priority:4,flag:1,other:11; unsigned short attr:14,enabled:1,other2:1; unsigned int x:7,y:7,bank:3,rest:15; char pad1c[8]; unsigned short a:8,b:8; unsigned short c:8,d:8; } Obj;
typedef struct { char pad[0x1c]; unsigned int a:8,b:8; } InitObj;
extern unsigned int func_ov017_021b2280(unsigned int x);
extern char *func_ov017_021b6264(Menu *p,int index);
extern int func_ov017_021b66a8(int *p);
extern void func_ov017_021b4334(int tile,char *buf,char *text,int size,int flags);
extern void func_02094504(int value,void *dst,int size);
extern int func_0201d47c(InitObj *o);
extern int func_0201e5b8(Obj *o);
extern void *func_02006c0c(char *name,int heap,int flags);
extern char *func_0202c0c0(int id);
extern int OS_SPrintf(char *buffer, const char *format, ...);
extern void func_02093820(void);
extern void Task_Invoke(void *p);
extern char data_ov017_021b8610[];
extern char data_ov017_021b8180[],data_ov017_021b819c[],data_ov017_021b81b8[],data_ov017_021b81d4[],data_ov017_021b81f0[];
extern struct { char pad[0xa68]; u32 packed; u32 bits0,bits1; unsigned int bits2:16,unused:16; struct {u16 number; char pad[6];} rows[17]; } data_02104f4c;
extern struct {char pad[0x1ce];u8 a,b;int pad1; int current;} data_ov017_021b8894;
extern struct {char pad[0xd0];u16 current;char pad2[6];u16 field;} data_ov017_021b8994;
int func_ov017_021b4570(Menu *p,int mode) {
    char buffer[0x700];
    char number[32];
    Obj obj;
    u32 bits[2];
    int selected;
    int n;
    u32 mask;
    func_02094504(0,data_ov017_021b8610,0x6c);
    p->mode=mode;
    if(mode==3) {
        int i;
        bits[0]=data_02104f4c.bits0;
        bits[1]=data_02104f4c.bits1&0xfff;
        p->current=data_ov017_021b8894.current;
        p->count=func_ov017_021b2280(bits[0]);
        p->count+=func_ov017_021b2280(bits[1]);
        selected=0;n=0;
        for(i=0;i<64;i++) {
            if(bits[i/32]&(1<<(i%32))) {
                p->choices[n]=i+1;
                if(i+1==p->current) selected=n;
                n++;
            }
        }
        if(selected>=5) {p->top=selected-4;p->cursor=selected-p->top;}
        else {p->top=0;p->cursor=selected;}
    } else {
        switch(mode) {
        case 0: {
            int j;
            p->current=data_ov017_021b8894.a;
            mask=(u16)data_02104f4c.packed&0xfff;
            p->count=func_ov017_021b2280(mask);
            selected=0;n=0;
            for(j=0;j<12;j++) {
                if(mask&(1<<j)) {
                    p->choices[n]=j+1;
                    if(j+1==p->current) selected=n;
                    n++;
                }
            }
            break;
        }
        case 1: {
            int j;
            p->current=data_ov017_021b8894.b;
            mask=(u16)(data_02104f4c.packed>>16)&0xff;
            p->count=func_ov017_021b2280(mask);
            selected=0;n=0;
            for(j=0;j<8;j++) {
                if(mask&(1<<j)) {
                    p->choices[n]=j+1;
                    if(j+1==p->current) selected=n;
                    n++;
                }
            }
            break;
        }
        case 2: {
            int j;
            p->current=data_ov017_021b8994.current;
            mask=data_02104f4c.bits2;
            p->count=func_ov017_021b2280(mask);
            selected=0;n=0;
            for(j=0;j<16;j++) {
                if(mask&(1<<j)) {
                    p->choices[n]=j+1;
                    if(j+1==p->current) selected=n;
                    n++;
                }
            }
            if(p->current==0) {data_ov017_021b8994.current=p->choices[0];data_ov017_021b8994.field=16;}
            break;
        }
        }
        if(selected>=5) {p->top=selected-4;p->cursor=selected-p->top;}
        else {p->top=0;p->cursor=selected;}
    }
    func_ov017_021b66a8((int *)p);
    if(p->count>5) {
        int i;
        for(i=-1;i<(p->count>5?5:p->count)+1;i++) {
            if(p->top+i>=0) {
                if(p->mode!=2) {
                    func_ov017_021b4334((u16)(0x288+((p->top+1+i)%7)*14),buffer,func_ov017_021b6264(p,p->top+i),0x700,1);
                } else {
                    func_ov017_021b4334((u16)(0x288+((p->top+1+i)%7)*14),buffer,func_ov017_021b6264(p,p->top+i),0x600,0);
                    OS_SPrintf(number,func_0202c0c0(0x6ca),data_02104f4c.rows[p->choices[p->top+i]].number+1);
                    func_ov017_021b4334((u16)(0x2ea+((p->top+1+i)%7)*12),buffer,number,0x200,0);
                }
            }
        }
    } else {
        int i;
        for(i=0;i<(p->count>5?5:p->count);i++) {
            if(p->mode!=2) {
                func_ov017_021b4334((u16)(0x288+((i+1)%7)*14),buffer,func_ov017_021b6264(p,i),0x700,1);
            } else {
                int row=(i+1)%7;
                func_ov017_021b4334((u16)(0x288+row*14),buffer,func_ov017_021b6264(p,i),0x600,0);
                OS_SPrintf(number,func_0202c0c0(0x6ca),data_02104f4c.rows[p->choices[i]].number+1);
                func_ov017_021b4334((u16)(0x2ea+row*12),buffer,number,0x200,0);
            }
        }
    }
    p->selected=p->top+p->cursor;
    *(volatile u16 *)0x0400100c=(*(volatile u16 *)0x0400100c&0x43)|0xf88;
    func_0201d47c((InitObj *)&obj);
    switch(p->mode) {
    case 0:obj.resource=func_02006c0c(data_ov017_021b8180,4,0);break;
    case 1:obj.resource=func_02006c0c(data_ov017_021b819c,4,0);break;
    case 2:obj.resource=func_02006c0c(data_ov017_021b81b8,4,0);break;
    case 3:obj.resource=func_02006c0c(data_ov017_021b81d4,4,0);break;
    }
    obj.priority=7;obj.a=0;obj.c=32;obj.size=0x600;obj.flag=1;obj.bank=2;obj.tile=0x200;obj.b=0;obj.d=16;obj.enabled=1;obj.y=1;
    func_02093820();
    func_0201e5b8(&obj);
    Task_Invoke(obj.resource);
    func_0201d47c((InitObj *)&obj);
    obj.resource=func_02006c0c(data_ov017_021b81f0,4,0);
    obj.priority=7;obj.size=0x880;obj.tile=0x200;obj.a=0;obj.c=27;obj.bank=7;obj.b=0;obj.x=1;obj.d=2;obj.enabled=1;
    {int line; for(line=0;line<(p->count>5?5:p->count);line++) {obj.y=line*3+2;func_0201e5b8(&obj);}}
    Task_Invoke(obj.resource);
    {volatile u32 *reg=(volatile u32 *)0x04001000;u32 field=(*reg&0x1f00)>>8;*reg=(*reg&~0x1f00)|((field|4)<<8);}
    return 1;
}
