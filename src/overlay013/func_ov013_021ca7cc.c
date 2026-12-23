typedef unsigned int u32;
typedef struct { u32 low:16; u32 state:8; u32 high:8; } State;
typedef struct { u32 low:16; u32 page:2; u32 mode:3; u32 high:11; } Mode;
typedef struct { u32 timer:8; u32 timer2:8; u32 flag:1; u32 high:15; } Flags;
typedef struct { u32 level:8; u32 rest:24; } Byte;
typedef struct { u32 bit:1; u32 rest:31; } Bit;
typedef struct { u32 index:4; u32 rest:28; } Index;
typedef struct OvTask_021ac72c { unsigned int flags,unk04,unk08,unk0c; void (*callback)(struct OvTask_021ac72c *); } OvTask_021ac72c;
typedef struct { char pad[0x124]; OvTask_021ac72c task; char gap[0x1c]; Index index; Flags flags; u32 stepLow:16; u32 step:8; u32 stepHigh:8; char gap2[8]; Mode mode; signed char items[4]; u32 level:8; u32 levelRest:24; int bits; int cursor; Bit bit; } Work;
typedef struct { char pad[0x178]; int fade; char gap[0x1c]; State state; } Base;
typedef struct { char pad[0x900]; u32 low:11; u32 flag:1; u32 high:20; u32 bits; } System;
typedef struct { char pad[0x3c]; int page[2]; } Global;
typedef struct { char pad[0x140]; u32 flags; } Display;
typedef struct { signed int kind:8; signed int title:8; signed int body:8; signed int pad:8; } Entry;
typedef struct { Entry entries[6]; } Table;
typedef struct { char pad[0x18]; u32 low:16; u32 value:8; u32 high:8; } Item;
extern Work data_ov013_021cbc3c;
extern Base data_ov013_021cbc00;
extern char data_021040ac[];
extern Display data_ov000_021c73e4;
extern Table data_ov013_021cb7b4;
extern char data_ov013_021cbbb0[],data_ov013_021cbbd0[],data_ov013_021cbbe8[];
extern char *GetSystemWork(void);
extern void Ov013_SetBlendAlpha(void);
extern void Ov013_SetPage(int page,int reverse);
extern int Ov013_GetPageCount(void);
extern void func_ov013_021ca2b8(int);
extern int func_ov013_021ca70c(void);
extern void func_02005ca0(int which);
extern void func_02005e20(int which);
extern int func_02018b48(void);
extern char *func_02018b94(void);
extern void func_02019640(unsigned int value);
extern int func_0201a5f4(int mode);
extern void func_0201a778(int a0,char *a1);
extern unsigned int func_0201a84c(int mode);
extern int func_0201a920(int x);
extern void func_0201a9d0(int,char *);
/* Original supplies an additional output buffer in r1. */
extern int func_0201aaa0(int x,char *out);
extern int func_0201be98(void);
extern int func_0201bf4c(void);
extern void func_0201c198(int value);
extern char *func_0201c6a0(void);
extern char *func_0202c0c0(int id);
extern void func_ov000_021ab4bc(int idx,int val);
extern void func_ov000_021ab4ec(int idx,int val);
extern void func_ov000_021ab5d8(int idx,int a,int b);
extern void func_ov000_021ab62c(int idx,int a,int b);
extern void func_ov000_021ab688(int idx,int a,int b);
extern int func_ov000_021ab6cc(void);
extern void func_ov000_021ab740(int a,int b);
extern void func_ov000_021ab8f8(void);
extern void func_ov000_021ac72c(OvTask_021ac72c *t);
extern void func_ov000_021adc30(unsigned int);
extern void func_ov000_021add44(char *,int);
extern void func_ov000_021ae394(unsigned int index,int a,int b,unsigned int mode);
extern int func_ov000_021ae48c(void);
extern unsigned func_ov000_021ae4ac(void);
extern void func_ov000_021aed18(unsigned int);
extern int func_ov000_021af378(void);
extern int func_ov000_021af3f0(void);
extern void func_ov000_021af420(void);
extern void func_ov000_021b2198(int);
extern void func_ov000_021b12a4(int);
extern void func_ov000_021b13b8(char *);
extern int func_ov000_021b142c(void);
extern int func_ov000_021b1e40(char *);
extern void func_ov000_021b1ab4(void);
int func_ov013_021ca7cc(void) {
    Work *w=&data_ov013_021cbc3c;
    int done=0;
    char text2[33];
    char text[33];
    Table table;
    int a,b,c;
    int count;
    OvTask_021ac72c *task;
    char *ptr;
    data_ov000_021c73e4.flags |= 0x40;
    Ov013_SetBlendAlpha();
    data_ov013_021cbc00.fade-=0x800;
    switch(data_ov013_021cbc00.state.state) {
    case 0:
        if(*(int *)(data_021040ac+0x3c)!=0) {
            switch(*(int *)(data_021040ac+0x3c)-1) { case 0: case 1: w->bit.bit=1; break; }
            Ov013_SetPage(*(int *)(data_021040ac+0x3c)-1,1);
            {
                w->level=0;
                w->step=2;
                *(int *)(data_021040ac+0x3c)=0;
            }
            break;
        }
        if(func_ov000_021ae48c()!=0) {
            a=func_ov000_021ae4ac();
            if(a==0) {
                if(((System *)GetSystemWork())->flag==0) func_ov000_021ab740(0,16);
                w->step=15;
            } else {
                a=w->items[a-1];
                if(a==-1) {
                    a=w->mode.page+1;
                    if((u32)a>=(u32)Ov013_GetPageCount()) w->mode.page=0;
                    else w->mode.page=a;
                    func_ov013_021ca2b8(w->mode.page);
                } else {
                    Ov013_SetPage(a,0);
                    func_ov000_021af420();
                    w->step++;
                }
            }
        }
        break;
    case 1:
        if(func_ov000_021af378()==0) {
            w->level=255;
            func_ov000_021ab4bc(1,1);
            func_ov000_021ab5d8(1,1,2);
            func_ov000_021ab688(1,0,16);
            w->step++;
        }
        break;
    case 2:
        a=w->level-16;
        if(a<0) a=0;
        b=255-a;
        func_ov000_021ab688(1,b*16/255,16-b*16/255);
        w->level=(unsigned char)a;
        if(a==0) w->step++;
        break;
    case 3:
        func_ov000_021ab62c(1,1,0);
        func_0201c198(3);
        func_02019640(w->mode.mode+0x75);
        func_ov000_021aed18(1);
        if(func_0201be98()!=0 || func_0201bf4c()!=0) {
            func_ov000_021b2198(0);
            func_0201c6a0();
            func_ov000_021b12a4(*(int *)func_02018b94());
            func_ov000_021aed18(0);
            w->flags.flag=1;
            w->step++;
            func_ov000_021af3f0();
        } else {
            ptr=0;
            func_ov000_021b2198(1);
            func_ov000_021adc30(9);
            switch(w->mode.mode) {
            case 0:
                if(w->bit.bit) w->bits=0;
                else w->bits=func_0201a5f4(0);
                break;
            case 1:
                if(w->bit.bit) w->bits=0;
                else w->bits=func_0201a84c(0);
                break;
            default:
                if(!w->flags.flag) ptr=data_ov013_021cbbb0;
                break;
            }
            func_ov000_021aed18(0);
            if(ptr) func_ov000_021b13b8(ptr);
            func_ov000_021ab62c(1,1,0);
            w->cursor=0;
            if(w->bits!=0) {
                w->step=5;
                func_ov000_021af3f0();
            } else if(w->flags.flag) {
                func_ov000_021af420();
                w->step++;
                func_ov000_021aed18(1);
                w->step=10;
                w->flags.flag=0;
            } else if(func_ov013_021ca70c()==0) {
                func_ov000_021af420();
                w->step++;
                func_ov000_021aed18(1);
                w->step=10;
            } else {
                w->step=9;
                func_ov000_021af3f0();
            }
        }
        break;
    case 4:
        if(func_ov000_021b142c()!=0) {
            if(func_02018b48()!=0) {
                if(((System *)GetSystemWork())->flag==0) func_ov000_021ab740(0,16);
                w->step=15;
            } else w->step=3;
        }
        break;
    case 5:
        while(!(w->bits & (1<<w->cursor))) w->cursor++;
        func_0201aaa0(w->cursor,text2);
        w->bits &= ~(1<<w->cursor);
        w->cursor++;
        func_ov000_021b13b8(text2);
        w->step++;
        break;
    case 6:
        if(func_ov000_021b142c()!=0) {
            if(w->bits!=0) w->step=5;
            else if(func_ov013_021ca70c()==0) {
                func_ov000_021af420();
                w->step++;
                func_ov000_021aed18(1);
                w->step=10;
            } else w->step=9;
        }
        break;
    case 7:
        a=1<<w->cursor;
        if(w->bits==0) {
            func_ov000_021af420();
            w->step++;
            func_ov000_021aed18(1);
            w->step=10;
            w->bit.bit=0;
        } else {
            while(!(w->bits & (1<<w->cursor))) { w->cursor++; a<<=1; }
            switch(a) {
            case 0x80:
                a=0;
                while(!(((System *)GetSystemWork())->bits & (1<<a))) a++;
                ((Item *)func_02018b94())->value=a+1;
                ((System *)GetSystemWork())->bits &= ~(1<<a);
                if(((System *)GetSystemWork())->bits==0) w->bits &= ~(1<<w->cursor);
                func_0201a778(w->cursor,text);
                break;
            case 0x100:
                if(!(func_0201a5f4(1)&0x100)) w->bits &= ~(1<<w->cursor);
                func_0201a778(w->cursor,text);
                break;
            case 0x8000: case 0x10000: case 0x20000: case 0x40000: case 0x80000: case 0x100000:
                func_0201a920(a);
                w->bits &= ~(1<<w->cursor);
                func_0201a9d0(w->cursor,text);
                w->cursor++;
                break;
            default:
                func_0201aaa0(w->cursor,text);
                w->bits &= ~(1<<w->cursor);
                w->cursor++;
                break;
            }
            func_ov000_021b13b8(text);
            w->step++;
        }
        break;
    case 8:
        if(func_ov000_021b142c()!=0) {
            if(w->bits!=0) w->step=7;
            else {
                func_ov000_021af420();
                w->step++;
                func_ov000_021aed18(1);
                w->step=10;
                w->bit.bit=0;
            }
        }
        break;
    case 9:
        if(func_ov000_021ae48c()!=0) {
            a=func_ov000_021ae4ac();
            if(a==3 || a==0) {
                switch(w->mode.mode) {
                case 0:
                    w->bits=func_0201a5f4(1);
                    w->step=7;
                    w->cursor=0;
                    break;
                case 1:
                    w->bits=func_0201a84c(1);
                    w->step=7;
                    w->cursor=0;
                    break;
                default:
                    func_ov000_021af420();
                    w->step++;
                    func_ov000_021aed18(1);
                    break;
                }
            } else {
                if(((System *)GetSystemWork())->flag==0) func_ov000_021ab740(0,16);
                w->step=15;
                func_ov000_021aed18(1);
            }
        } else if(func_ov000_021b142c()!=0) {
            func_ov000_021af420();
            w->step++;
            func_ov000_021aed18(1);
        }
        break;
    case 10:
        if(func_ov000_021af378()==0) {
            w->level=255;
            func_ov000_021ab4bc(1,1);
            func_ov000_021ab5d8(1,1,2);
            w->step++;
        }
        break;
    case 11:
        a=w->level-16;
        if(a<0) a=0;
        func_ov000_021ab688(1,a*16/255,16-a*16/255);
        w->level=(unsigned char)a;
        if(a==0) {
            func_ov000_021af3f0();
            func_ov000_021ab4ec(1,1);
            w->step++;
        }
        break;
    case 12:
        if(func_ov000_021af378()==0) {
            func_ov013_021ca2b8(w->mode.page);
            func_ov000_021add44(func_0202c0c0(0x709),0);
            w->step=0;
        }
        break;
    case 13:
        if(w->flags.timer>=30) {
            table=data_ov013_021cb7b4;
            a=w->index.index-1;
            c=table.entries[a].kind;
            if(c==-1) {
                if(((System *)GetSystemWork())->flag==0) func_ov000_021ab740(0,16);
                w->step=15;
            } else {
                b=func_ov000_021b1e40(func_0202c0c0(table.entries[a].title+0x51d));
                a=func_ov000_021b1e40(func_0202c0c0(table.entries[a].body+0x521));
                func_ov000_021ae394(c,b,a,1);
                w->step++;
            }
            w->flags.timer=0;
        }
        break;
    case 14:
        if(func_ov000_021ae48c()!=0) {
            a=func_ov000_021ae4ac();
            if(a!=0) {
                if(w->index.index==4) {
                    switch(a) {
                    case 1: func_ov000_021b13b8(data_ov013_021cbbd0); w->step=17; break;
                    case 2: func_ov000_021b13b8(data_ov013_021cbbe8); w->step=17; break;
                    }
                } else {
                    if(((System *)GetSystemWork())->flag==0) func_ov000_021ab740(0,16);
                    w->step++;
                }
            } else w->step=0;
        }
        break;
    case 15:
        if(func_ov000_021ab6cc()!=0) done=1;
        break;
    case 17:
        if(func_ov000_021b142c()!=0) {
            func_ov000_021add44(func_0202c0c0(0x515),1);
            w->step=0;
        }
        break;
    case 16:
        w->flags.timer2++;
        if(w->flags.timer2>=30) {
            if(((System *)GetSystemWork())->flag==0) func_ov000_021ab740(0,16);
            w->step=15;
        }
        break;
    }
    task=&w->task;
    for(count=0;(u32)count<1;count++) { func_ov000_021ac72c(task); task++; }
    func_ov000_021b1ab4();
    func_02005e20(1);
    func_02005e20(2);
    func_02005ca0(1);
    func_02005ca0(2);
    func_ov000_021ab8f8();
    return done;
}
