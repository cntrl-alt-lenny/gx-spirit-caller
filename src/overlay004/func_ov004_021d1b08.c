typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int f0,f4; short next,f0a; } Node;
typedef struct { int scale,mode,unused[2]; void *entry; } Record;
typedef struct { unsigned int a,b,c; } Triple;
struct Obj;
typedef struct { int tick; char p4[0x50]; int mode; char p58[8]; int busy; char p64[0x38]; int a9c,aa0; char pa4[0x3b68]; int counts[2],cards[2][10],selected[2],flags[2],transition[2],unknown,cursor,selection,unk88,status; char tail[0x15c8]; u16 anim[2][128]; char gap[0x156]; u16 still[128]; char end[0x8e2]; Record rec; void *obj0,*obj1; char p5fac[0x9c]; int model[21]; } State; extern State data_ov004_0220b500;
extern const Triple data_ov004_02200e0c, data_ov004_02200e24;
extern short data_020bef80[];
extern char data_021a1974[];
extern struct { char pad[0xfc]; u32 flags; } data_021a18b8;
extern Node *func_02005dac(int,int);
extern int func_0201d014(void);
extern int func_02021c28(void);
extern void *func_0202c9b0(void);
extern int func_0202cdf8(void);
extern int func_02037208(int,int,int,int);
extern int func_0207fd28(void *,int);
extern void func_020822a0(const Triple *);
extern void func_020822c8(const Triple *);
extern void func_020822f0(void);
extern void func_02084aec(struct Obj *);
struct Mtx33; extern void MTX_Identity33_(struct Mtx33 *);
extern int func_0208e014(void);
extern u16 *func_0208e1cc(void);
extern void func_020944a4(int,int,int);
extern void MI_Copy36B(const void *,void *);
extern void func_ov004_021ca0a4(Record *,int,int,int,void *,int);
extern void *func_ov004_021ca128(Record *,int,int,int,char *,int);
extern void func_ov004_021cfd6c(int,int,int);
extern void func_ov004_021d0168(int);
extern void func_ov004_021d03ec(int);
extern void func_ov004_021d1a38(int,int,int,int);
#define REC (&state->rec)
void func_ov004_021d1b08(void) {
    State *state = &data_ov004_0220b500;
    Triple v,w;
    int matrix[9];
    struct { u32 a; u16 b; } obj, obj2;
    int j,x,slot;
    u32 attr;
    int base,side,y,n,t,phase,a,b,row,col;
    u16 value;
    if (state->mode!=15) {
        for(side=0,base=0;side<2;side++,base+=10) {
            int *count;
            y=side ? 0x25:0x6a;
            /* &state->counts[side] (0x3c0c); the member form does not match. */
            count=(int *)((char *)state + ((u32)side << 2) + 0x3c0c);
            attr=(unsigned char)(y-3)|0x80002000;
            for(j=0,x=9,slot=15;j<10;x+=23,slot+=23,j++) {
                if(j<*count) {
                    obj.a=attr|((x&511)<<16);
                    obj.b=(((j+base)*1024+0x10000)/128)|0x2400;
                    func_020944a4((int)&obj,(int)func_02005dac(2,0),6);
                } else func_ov004_021ca0a4(REC,2,slot,y,0,side+6);
            }
            if(*count!=0 && state->flags[1-side]!=0 && (state->flags[1-side]&~0x1b)!=0)
                func_ov004_021ca0a4(REC,2,state->selected[side]*23+15,y+2,0,4);
            if(state->flags[side]!=0)
                func_ov004_021ca0a4(REC,2,side?0x5a:0x8f,side?8:0xa3,0,5);
        }
        if(state->busy==0) {
            switch(state->selection) {
            case 0:
                func_ov004_021d1a38(state->cursor*23+15,0x25,20,26);
                if(state->cursor<state->counts[1]) func_ov004_021d0168(state->cards[1][state->cursor]);
                else func_ov004_021d0168(0);
                break;
            case 1:
                func_ov004_021d1a38(state->cursor*23+15,0x6a,20,26);
                if(state->cursor<state->counts[0]) func_ov004_021d0168(state->cards[0][state->cursor]);
                else func_ov004_021d0168(0);
                break;
            case 2: func_ov004_021d1a38(0x29,0x89,0xae,0x15); break;
            }
        }
        func_ov004_021ca0a4(REC,2,0x29,0x89,0,(state->a9c==1)+8);
        func_ov004_021cfd6c(0x20,0x8d,0);
        func_ov004_021ca128(REC,2,10,0x51,0,(state->selection==0)+1);
        func_ov004_021ca128(REC,2,0xe7,0x51,0,(state->selection==0)+1);
        func_0207fd28(state->obj0,0x1000);
        func_0207fd28(state->obj1,0x1000);
        func_ov004_021ca0a4(REC,2,0xe0,0xa4,0,state->aa0==1);
    } else {
        int base;
        int *cards;
        int side;
        int *selected;
        int t;
        t=state->transition[1];
        if(state->transition[0]<=t) t=state->transition[0];
        if(t==128) func_02037208(0x5f,-1,0,1);
        if(t>=128)t=128;
        /* ((State *)cards)->cards[0] is state->cards[side]; starting from state->cards does not match. */
        for(side=0,base=0,cards=(int *)state;side<2;base+=10,cards+=10,side++) {
            int frame;
            frame=side?t:128-t;
            y=((128-frame)*37+frame*106)/128;
            /* &state->selected[side] (0x3c64); the member form does not match. */
            selected=(int *)((char *)state + ((u32)side << 2) + 0x3c64);
            n=(base+state->selected[(u32)side])*1024+0x10000;
            obj2.a=(unsigned char)(y-3)|0x80702000;
            obj2.b=n/128|0x2800;
            func_020944a4((int)&obj2,(int)func_02005dac(2,0),6);
            if(state->busy==0 && state->selection==(side==0)) {
                func_ov004_021d1a38(0x76,y,20,26);
                if(t==0)func_ov004_021d0168(((State *)cards)->cards[0][*selected]);
            }
            if(state->transition[side]!=0)
                func_ov004_021ca0a4(REC,2,side?0x5a:0x8f,side?8:0xa3,0,5);
        }
        if(state->busy==0) {
            switch(state->selection) {
            case 2:func_ov004_021d1a38(0x2f,0x89,0x4a,0x15);break;
            case 3:func_ov004_021d1a38(0x84,0x89,0x4a,0x15);break;
            }
        }
        if(t!=0 && t<64)func_ov004_021d0168(state->cards[0][state->selected[0]]);
        else if(t!=0)func_ov004_021d0168(state->cards[1][state->selected[1]]);
        func_ov004_021ca128(REC,2,10,0x51,0,1);
        func_ov004_021ca128(REC,2,0xe7,0x51,0,1);
        func_0207fd28(state->obj0,0x1000);
        func_0207fd28(state->obj1,0x1000);
        func_ov004_021ca0a4(REC,2,0x2f,0x89,(void *)3,(state->a9c==1)+10);
        func_ov004_021ca0a4(REC,2,0x84,0x89,(void *)3,(state->aa0==1)+10);
    }
    if(func_0202c9b0()!=0) {
        n=0x1000;
        if(state->mode==15) {
            int progress=state->transition[1];
            if(state->transition[0]<=progress)progress=state->transition[0];
            n=progress-64;
            if(n<0)n=-n;
            if(n>32)n=32;
            n=data_020bef80[((n<<9)>>4)*2];
        }
        func_ov004_021d03ec(n);
        v=data_ov004_02200e24;
        w=data_ov004_02200e0c;
        MTX_Identity33_((struct Mtx33 *)matrix);
        MI_Copy36B(matrix,data_021a1974);
        data_021a18b8.flags&=~0xa4;
        func_020822a0(&v);
        func_020822c8(&w);
        func_020822f0();
        func_02084aec((struct Obj *)data_ov004_0220b500.model);
        if(func_0202cdf8()!=0)func_ov004_021ca0a4(REC,2,0xe3,0,0,(state->status==1)+2);
    } else {
        u16 *p=func_0208e1cc();
        n=((func_0201d014()<<2)+1)|0x5000;
        p[30]=n;p[31]=n+1;p[62]=n+2;p[63]=n+3;
    }
    phase=(state->tick/20)%12;
    a=0;b=0;
    if(phase>=3 && phase<6)a=phase-2;
    if(phase>=9 && phase<12)b=phase-8;
    for(row=0;row<4;row++) {
        for(col=0;col<4;col++) {
            if(a!=0)value=state->anim[0][(a-1)*4+row*32+col];
            else value=state->still[row*32+col];
            (((u16 *)func_0208e014())+row*32+col)[107]=value;
            if(b!=0)value=state->anim[1][(b-1)*4+row*32+col];
            else value=state->still[6+row*32+col];
            (((u16 *)func_0208e014())+row*32+col)[113]=value;
        }
    }
    func_02021c28();
}
