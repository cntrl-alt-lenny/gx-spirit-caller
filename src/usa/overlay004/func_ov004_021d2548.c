#include "../game/ov004_core.h"
#include <nitro/g2.h>
#include <nitro/mi.h>
#include <nnsys/g3d_glb.h>

typedef struct { unsigned int a,b,c; } triple_020822a0_t;
typedef struct { unsigned int a,b,c; } triple_020822c8_t;
struct Mtx33 { int v[9]; };
struct Obj;
typedef struct { char pad[0xd6]; u16 a[6],b[6]; } Map;
extern char data_02104e6c[];
typedef struct { char pad[0xfc]; u32 flags; } Flags;
extern Flags data_021a17d8;
extern short data_020bee8c[];
extern triple_020822a0_t data_ov004_02200ba0;
extern triple_020822c8_t data_ov004_02200b94;
extern char data_021a1894[];
extern int func_ov004_021d2470(void);
extern void func_ov004_021c9fc4(Ov004SpriteSheet *self,int a,int x,int y,int priority,int index);
extern int func_020371b8(int a,int b,int c,int d);
typedef struct { int f0, f4; short next, f0a; } Node;
extern Node *func_02005d90(int which, int slot_i);
extern void *func_0202c95c(void);
extern int func_0202cda4(void);
extern void func_ov004_021d030c(int a);
extern void MTX_Identity33_(struct Mtx33 *mtx);
extern void func_020821b8(const triple_020822a0_t *src);
extern void func_020821e0(const triple_020822c8_t *src);
extern void NNS_G3dDraw(struct Obj *o);
extern int func_0201cfc0(void);
extern int func_02021bd4(void);

int func_ov004_021d2548(void) {
    Ov004Scene *s = &data_ov004_0220b2a0;
    int touch, x, n, value;

    int rec;
    triple_020822a0_t a;
    triple_020822c8_t b;
    struct Mtx33 m;
    struct { u16 attr0,attr1,attr2; } obj;
    int first, second, phase, row, col, offset;
    u16 tile;
    touch=func_ov004_021d2470();
    rec=(int)&data_ov004_0220b2a0.sprites;
    func_ov004_021c9fc4((Ov004SpriteSheet *)rec,2,8,9,2,13);
    func_ov004_021c9fc4((Ov004SpriteSheet *)rec,2,10,10,2,14);
    {
    x=113;
    n=*(int *)(data_02104e6c+0xa60);
    if(n>9999999)n=9999999;
    func_ov004_021c9fc4(&s->sprites,2,x,9,2,25);
    x-=14;
    do {
        func_ov004_021c9fc4(&s->sprites,2,x,9,2,n%10+15);
        n/=10;
        x-=11;
    }while(n>0);
    }
    {
    value=s->unk3c74[1];
    if(s->unk3c74[0]<=value)value=s->unk3c74[0];
    if(value==128)func_020371b8(95,-1,0,1);
    if(value>=128)value=128;
    if(value>1) {
        int y=value*90/128;
        int size=((s->selectedCard[1]+10)*1024+65536)/128;
        *(u32 *)&obj=0x80702000 | (y&255);
        obj.attr2=0x2c00 | size;
        MIi_CpuCopy16((int)&obj,(int)func_02005d90(2,0),6);
    }
    func_ov004_021c9fc4(&s->sprites,2,224,164,1,touch);
    if(func_0202c95c()!=0) {
        int alpha=4096;
        if(s->step==15) {
            int limit=s->unk3c74[1];
            if(s->unk3c74[0]<=limit)limit=s->unk3c74[0];
            alpha=limit-64;
            if(alpha<0)alpha=-alpha;
            if(alpha>32)alpha=32;
            alpha=data_020bee8c[((alpha<<9)>>4)*2];
        }
        func_ov004_021d030c(alpha);
        a=data_ov004_02200ba0;
        b=data_ov004_02200b94;
        MTX_Identity33_(&m);
        MI_Copy36B(&m,data_021a1894);
        data_021a17d8.flags&=~0xa4u;
        func_020821b8(&a);
        func_020821e0(&b);
        NNS_G3dGlbFlushP();
        NNS_G3dDraw((struct Obj *)data_ov004_0220b2a0.modelState);
        if(func_0202cda4()!=0) {
            func_ov004_021c9fc4(&s->sprites,2,227,0,0,(s->unk3c8c==1)+2);
        }
    } else {
        u16 *p=(u16 *)G2_GetBG1ScrPtr();
        int t=(func_0201cfc0()*4+1)|0x5000;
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
            if(first)tile=s->cardTiles[0][(first-1)*4+offset+col];
            else tile=s->tiles[107+offset+col];
            ((Map *)((u16 *)G2_GetBG3ScrPtr()+offset))->a[col]=tile;
            if(second)tile=s->cardTiles[1][(second-1)*4+offset+col];
            else tile=s->tiles[113+offset+col];
            ((Map *)((u16 *)G2_GetBG3ScrPtr()+offset))->b[col]=tile;
        }
    }
    return func_02021bd4();
}
