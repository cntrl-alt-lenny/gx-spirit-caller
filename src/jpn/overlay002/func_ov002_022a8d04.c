#include <nnsys/g2d.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 side:1; u16 kind:5; u16 idx:8; u16 pad:2; } Bits;
typedef struct { u32 packed; u16 tag; } Event;
extern char data_ov002_022d0eb8[];
typedef struct { int x, y; } Point;
extern void func_ov002_022a6cc8(Point *out, char *tbl, int side, int kind, int extra);
static inline void getPoint(Point *result, char *self, int side, int kind, int idx) {
    Point tmp;
    func_ov002_022a6cc8(&tmp,self,side,kind,idx);
    *result=tmp;
}

static inline u32 pack(int x, int y, u32 flags) {
    return flags | (y & 255) | ((u32)x << 23 >> 7);
}

void func_ov002_022a8d04(char *self) {
    Point start;
    Event a;
    int i = *(int *)(self+0x5e4)-1-(*(int *)(self+0x5e8)>0);
    int frame;
    u32 flip;
    Bits *v;
    if (*(int *)(self+0x5e8)!=0) {
        if (*(int *)(self+0x5e8)>0) { frame=(16-*(int *)(self+0x5e8))/4; flip=0; }
        else { frame=(-1-*(int *)(self+0x5e8))/4; flip=0x10000000; }
        v=(Bits *)(self+0x5c4);
        getPoint(&start,self,v[i+1].side,v[i+1].kind,v[i+1].idx);
        a.packed=pack(start.x-16, start.y-16, 0x80002000) | flip;
        a.tag=0x1400 | ((frame*1024+0xb980)/128);
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&a,1);
    }
    {
    u32 seen[2]={0,0};
    Point pos;
    Event b;
    for (;i>=0;i--) {
        v=(Bits *)(self+0x5c4)+i;
        getPoint(&pos,self,v->side,v->kind,v->idx);
        if (seen[v->side] & (1<<v->kind)) continue;
        seen[v->side] |= 1<<v->kind;
        b.packed=pack(pos.x-8, pos.y-8, 0x40002000);
        b.tag=0x1400 | (((i+1)%10*256+0xa480)/128);
        if(i+1>=10) {
            b.packed=pack(pos.x-5, pos.y-8, (b.packed&0xfe00ff00));
            NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&b,1);
            b.packed=pack(pos.x-13, pos.y-8, (b.packed&0xfe00ff00));
            b.tag=(b.tag&~0x3ff)|0x14b;
        }
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&b,1);
        b.packed=pack(pos.x-16, pos.y-16, 0x80002000);
        b.tag=0x1541;
        NNS_G2dEntryOamManagerOam(data_ov002_022d0eb8,&b,1);
    }
    }
}
