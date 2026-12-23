typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 id:13, extra:1, b14:1, stance:2, b17:1, active:1, b19:1, b20:1, b21:1, value:8, tail:2; } Card;
struct Rec { unsigned int id:13, flag13:1, mid:8, hi:8; };
typedef struct { u16 side:1, kind:5, index:8, f14:1, f15:1; } Ref;
typedef struct { u16 f0, f2, f4, f6; char pad[0x804]; int f80c, f810, f814; Card card; } Ctx;
extern Ctx data_ov002_022ce870;
extern int data_ov002_022cd65c[];
typedef struct { int value; char pad[0x864]; } Entry;
extern Entry data_ov002_022cf0a0[], data_ov002_022cf0a8[];
extern int data_ov002_022cf088;
extern int func_0202e1e0(int x);
extern int func_ov002_021b0b24(int self, int arg1);
extern void func_ov002_021b90e4(int *dst, const int *src);
extern int func_ov002_021b939c(int val);
extern int func_ov002_021b98d4(int player, int id);
extern void func_ov002_021ba924(int player, int kind, int extra);
extern void func_ov002_021baa58(int arg0, int kind, int v, struct Rec *p);
extern void func_ov002_021c2854(int player, int arg1, int arg2);
extern void func_ov002_021c2b74(int player, int id);
extern void *func_ov002_021c9310(int player, int kind, int extra);
extern int func_ov002_021c9718(int player, int kind, int extra);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern int func_ov002_0229acd0(int a,int b,int c,int d);
extern int func_ov002_0229c6e8(int arg);
void func_ov002_021cf1ec(void) {
    int flags, active, side, index, stance, kind, id;
    side = (data_ov002_022ce870.f0 & 0x8000) != 0;
    kind = data_ov002_022ce870.f2 & 0xff;
    id = data_ov002_022ce870.f6;

    Ref src, dst;
    Card *p;
    int v, packed;
    if (kind <= 10) index = (data_ov002_022ce870.f2 >> 8) & 0xff;
    else index = (u16)((u32)func_ov002_021b939c(id) >> 16);
    flags = data_ov002_022ce870.f4;
    stance = (flags & 0x30) != 0;
    active = flags & 1;
    switch (data_ov002_022ce870.f810) {
    case 0:
        if (kind == 14 && data_ov002_022cf0a0[side & 1].value - 1 != func_ov002_021b98d4(side,id)) {
            func_ov002_021c2b74(side,(u16)id);
            func_ov002_0229acd0(0x16,side,kind,id);
        }
        data_ov002_022ce870.f810++;
        break;
    case 1:
        if (func_ov002_0229c6e8(0x16) != 0) return;
        p = func_ov002_021c9310(side,kind,index);
        v = ((Card *)func_ov002_021c9310(side,kind,index))->value * 2 + p->extra;
        if (v != 0) func_ov002_0229acd0(0x1f,side,(u16)((unsigned char)kind | ((unsigned char)index << 8)),v);
        else data_ov002_022ce870.f80c = 0;
        data_ov002_022ce870.f810++;
        break;
    case 2:
        if (func_ov002_0229c6e8(0x1f) != 0) return;
        p = func_ov002_021c9310(side,kind,index);
        p->active = active;
        p->b19 = 0;
        p->b17 = 0;
        p->b20 = 0;
        if ((u32)stance <= p->stance) stance = p->stance;
        p->stance = stance;
        p->b21 = 0;
        func_ov002_021c2854(0,0x16da,1);
        func_ov002_021c2854(1,0x16da,1);
        func_ov002_021b90e4(&data_ov002_022cf088,(int *)p);
        if (side == (data_ov002_022cd65c[1] ^ 1) && active != 0) {
            func_ov002_021b0b24(0x26,1);
            if (func_0202e1e0(data_ov002_022ce870.card.id) != 0) func_ov002_021b0b24(0x27,1);
        }
        src.side = (u16)side;
        src.kind = (u16)kind;
        src.index = (u16)index;
        src.f15 = (u16)func_ov002_021c9718(side,kind,index);
        src.f14 = (u16)func_ov002_021c97ac(side,kind,index);
        dst.side = (u16)data_ov002_022ce870.card.extra;
        dst.kind = 15;
        dst.index = (u16)data_ov002_022cf0a8[dst.side & 1].value;
        func_ov002_021ba924(src.side,src.kind,index);
        v = 0;
        if (flags & 0x80) v = 0x80;
        if (flags & 0x2040) {
            int slot = (flags & 0x2000) ? 0xff : kind;
            packed = side | ((src.f15 << 2) | (src.f14 << 1));
            v = (u16)(0x40 | ((unsigned char)((packed & 15) | ((unsigned char)(slot & 15) << 4)) << 8));
        }
        func_ov002_021baa58(dst.side,dst.kind,v,(struct Rec *)&data_ov002_022cf088);
        dst.f15 = (u16)func_ov002_021c9718(dst.side,dst.kind,dst.index);
        dst.f14 = (u16)func_ov002_021c97ac(dst.side,dst.kind,dst.index);
        func_ov002_0229acd0(0x18,(u16)(data_ov002_022ce870.card.value * 2 + data_ov002_022ce870.card.extra),*(u16 *)&src,*(u16 *)&dst);
        data_ov002_022ce870.f810++;
        break;
    case 3:
        if (active != 0 && kind + index <= 10) func_ov002_0229acd0(0x4a,side,data_ov002_022ce870.card.value * 2 + data_ov002_022ce870.card.extra,0);
        data_ov002_022ce870.f810++;
        break;
    case 4:
        if (func_ov002_0229c6e8(0x4a) == 0) data_ov002_022ce870.f80c = 0;
        break;
    }
}
