typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { int f0,f4; short next,f0a; } Node;
typedef struct { u16 x,y; unsigned char width,height; } Ov016Rect;
struct Ov016State { int pad[6]; int value,kind; };
extern void func_ov016_021b5000(int,int,int,u16,int,int,int);
extern void func_ov016_021b5034(int,int,u64);
extern int func_ov016_021b277c(Ov016Rect *);
extern void func_ov016_021b3398(void *,int,int,u16 *);
extern int func_ov016_021b523c(struct Ov016State *);
extern int func_ov016_021b52c0(int,int);
/* The original caller supplies an additional palette parameter. */
extern int func_ov016_021b52d0(int,u16 *,const u16 *,int,...);
extern Node *func_02005d90(int,int);
extern void *func_02006190(void);
extern void func_020943b0(int,int,int);
extern char data_02104acc[];
struct Mode { u32 pad; u32 mode:3; u32 other:29; }; extern struct Mode data_02104e6c;
extern int data_ov016_021baad8[];
struct Colors { u16 v[5]; }; extern struct Colors data_ov016_021b8c8c;
extern u16 data_ov016_021b9024[],data_ov016_021b902e[],data_ov016_021b9038[],data_ov016_021b9042[],data_ov016_021b904c[];
extern char data_ov016_021ba9e4[];
typedef struct { u32 attr; u16 tile; } Sprite; typedef struct { u16 v[5]; } Rect;
int func_ov016_021b40e8(struct Ov016State *state) {
    int *p=(int *)state;
    int j,busy,cell,i;
    u16 *rect;
    Sprite sprite;
    struct Colors colors;
    if (p[0]!=1) return 0;
    busy=data_ov016_021baad8[2];
    func_ov016_021b5000((int)p,2,-1,13,45,0,0);
    func_ov016_021b5000((int)p,1,-1,13,116,0,0);
    cell=23;
    if ((*(u16 *)(data_02104acc+82)&0x200) && busy==0) cell=24;
    func_ov016_021b5000((int)p,0,cell,6,144,0,0);
    cell=25;
    if ((*(u16 *)(data_02104acc+82)&0x100) && busy==0) cell=26;
    func_ov016_021b5000((int)p,0,cell,236,144,0,0);
    func_ov016_021b5034((int)p,0,((u64)(u32)p[2]<<32)|(u64)(u32)p[1]);
    func_ov016_021b5034((int)p,1,((u64)(u32)p[4]<<32)|(u64)(u32)p[3]);
    i=11-p[5];
    sprite.attr=0x80000083|((((u32)(218-i*17-(i/4)*4)-2)&0x1ff)<<16);
    sprite.tile=128;
    func_020943b0((int)&sprite,(int)func_02005d90(1,0),6);
    colors=data_ov016_021b8c8c;
    rect=data_ov016_021b9024; cell=40;
    if(func_ov016_021b277c((Ov016Rect *)rect) && busy==0) cell++;
    func_ov016_021b3398(data_ov016_021ba9e4,0,cell,rect);
    rect=data_ov016_021b902e; cell=20;
    if(func_ov016_021b277c((Ov016Rect *)rect) && busy==0) cell++;
    func_ov016_021b3398(data_ov016_021ba9e4,0,cell,rect);
    rect=data_ov016_021b9038; cell=22;
    if(func_ov016_021b277c((Ov016Rect *)rect) && busy==0) cell++;
    func_ov016_021b3398(data_ov016_021ba9e4,0,cell,rect);
    rect=data_ov016_021b9042; cell=(data_02104e6c.mode)==0?24:28;
    if(func_ov016_021b277c((Ov016Rect *)rect) && busy==0) cell++;
    func_ov016_021b3398(data_ov016_021ba9e4,0,cell,rect);
    rect=data_ov016_021b904c; i=data_02104e6c.mode; cell=i==0?26:28+i*2;
    if(func_ov016_021b277c((Ov016Rect *)rect) && busy==0) cell++;
    func_ov016_021b3398(data_ov016_021ba9e4,0,cell,rect);
    for(j=0;j<10;j++) {
        rect=(u16 *)((Rect *)data_ov016_021b9024+(j+5));
        cell=j*2;
        if(func_ov016_021b277c((Ov016Rect *)rect) && busy==0) cell++;
        func_ov016_021b3398(data_ov016_021ba9e4,0,cell,rect);
    }
    if(func_02006190()==0 && busy==0) {
        i=func_ov016_021b52c0((int)p,func_ov016_021b523c(state));
        rect=(u16 *)((Rect *)data_ov016_021b9024+i);
        if(i==3) {
            sprite.attr=(((rect[0]-5)&511)<<16)|(((rect[1]-5)&255)|0xc0004000);
            sprite.tile=0x42b8;
            func_020943b0((int)&sprite,(int)func_02005d90(2,0),6);
            sprite.attr=(((rect[0]-5)&511)<<16)|((rect[1]+25)&255);
            sprite.tile=0x42ba;
            func_020943b0((int)&sprite,(int)func_02005d90(2,0),6);
            sprite.attr=(((rect[0]+27)&511)<<16)|(((rect[1]+25)&255)|0x40004000);
            sprite.tile=0x42bb;
            func_020943b0((int)&sprite,(int)func_02005d90(2,0),6);
            sprite.attr=(((rect[0]-5)&511)<<16)|(((rect[1]+33)&255)|0xc0004000);
            sprite.attr|=0x20000000;
            sprite.tile=0x42b8;
            func_020943b0((int)&sprite,(int)func_02005d90(2,0),6);
        } else if(i==4) {
            sprite.attr=(((rect[0]-5)&511)<<16)|(((rect[1]-5)&255)|0xc0000000);
            sprite.tile=0x42b8;
            func_020943b0((int)&sprite,(int)func_02005d90(2,0),6);
        } else {
            sprite.attr=(((rect[0]-5)&511)<<16)|(((rect[1]-5)&255)|0xc0000000);
            sprite.tile=0x42a8;
            func_020943b0((int)&sprite,(int)func_02005d90(2,0),6);
        }
        func_ov016_021b52d0((int)p,(u16 *)0x05000696,colors.v,5,0x00600100);
    }
    return 1;
}



