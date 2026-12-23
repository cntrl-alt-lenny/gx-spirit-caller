typedef unsigned short u16;
typedef unsigned int u32;
typedef union { u16 raw; struct { u16 side:1; u16 kind:5; u16 idx:8; u16 flag:1; u16 pad:1; }; } Bits;
typedef struct { int x,y; } Point;
struct State { char pad[0xa0]; int side,count,base; char pad2[8]; int phase; char tail[20]; };
typedef struct { char pad[0x3e0]; struct State players[2]; char pad2[24]; Bits current, spare, saved; } Board;
typedef struct { unsigned short f0; unsigned short flag0:1; unsigned short field:5; unsigned short:10; int pad[6]; int slots[3]; int pad2[5]; int a; int pad3; int b; } Obj;
typedef struct { char pad[0x50]; u16 held, prev, pressed, repeat; } Pad;
typedef struct { int f0; int player; } Duel;
typedef struct { char pad[0xc8]; int fc8; int fcc; int fd0; int busy; } Ctl;
typedef struct { int f0; char pad[0x1c]; int flag; } Cursor;
typedef struct { char pad[0xec]; u16 value; } Info;
extern Ctl data_ov002_022d0f2c;
extern Info data_ov002_022d1910;
extern Cursor data_ov002_022d1a48;
extern Pad data_02104bac;
extern Duel data_ov002_022cd73c;
extern const signed char data_ov002_022ca4a0[],data_ov002_022ca4b0[],data_ov002_022ca490[],data_ov002_022ca480[];
extern Obj data_ov002_022d1a9c;
extern int data_ov002_022d11bc[];
typedef struct { u32 pad:3; u32 page:2; u32 rest:27; } Page;
extern Page data_02104f50;
extern void func_ov002_022a6e04(Point *out, char *tbl, int side, int kind, int extra);
extern int func_ov002_022a6fec(int,int,int);
extern int func_ov002_0229e010(struct State *,int);
extern int func_ov002_0229da1c(void *,int);
extern void func_ov002_022a82d4(char *,int);
extern int func_ov002_022a8454(char *);
extern int func_02037208(int,int,int,int);
extern int func_ov002_022aea30(void *,int);
extern void func_ov002_022aead0(Obj *);
extern void func_ov002_022aeb60(void *);
extern void func_ov002_022aebec(Obj *);
extern int func_ov002_022ae718(unsigned short *);
extern int func_ov002_022a1870(int *);
extern void func_ov002_022aa7b8(void *);
#define RAW(b) ((b).raw)
static inline void CopyBits(Bits *dst, const Bits *src) { dst->raw=src->raw; }
static inline int GetKind(const Bits *b) { return b->kind; }
static inline int IsBusy(void) { return data_ov002_022d0f2c.busy>0; }static inline u16 Released(void) { return ~data_02104bac.prev & (data_02104bac.prev^data_02104bac.held); }
static inline void Move(Bits *p, const signed char *theirs, const signed char *ours) {
    int n=p->side==(data_ov002_022cd73c.player^1) ? theirs[p->kind] : ours[p->kind];
    _Bool flip=n<0;
    p->side ^= flip;
    p->kind=n<0 ? -1-n : n;
    p->idx=0;
}
static inline Point CursorPos(Board *board) {
    Point p;
    func_ov002_022a6e04(&p,(char *)board,board->current.side,board->current.kind,board->current.idx);
    return p;
}
static inline void Notify(void) {
    data_ov002_022d1a48.flag=1;
    data_ov002_022d1910.value=0xffff;
}
void func_ov002_022a74e0(Board *board) {
    Bits b;
    int changed=0;
    switch (IsBusy()) {
    case 0:
        break;
    default:
        return;
    }
    CopyBits(&b,&board->current);
    if (!(data_02104bac.prev&4)) {
        for (;;) {
            if (!(data_02104bac.repeat&0x40)) break;
            Move(&b,data_ov002_022ca4b0,data_ov002_022ca4a0);
            if (b.kind==11) {
                int side=b.side;
                if (board->players[side].count==0) { CopyBits(&board->current,&b); continue; }
                b.idx=func_ov002_0229e010(&board->players[side],CursorPos(board).x);
            } else if (GetKind(&board->current)==11) {
                b.kind=func_ov002_022a6fec((int)board,b.side,CursorPos(board).x);
            }
            break;
        }
        for (;;) {
            if (!(data_02104bac.repeat&0x80)) break;
            Move(&b,data_ov002_022ca4a0,data_ov002_022ca4b0);
            if (b.kind==11) {
                int side=b.side;
                if (board->players[side].count==0) { CopyBits(&board->current,&b); continue; }
                b.idx=func_ov002_0229e010(&board->players[side],CursorPos(board).x);
            } else if (GetKind(&board->current)==11) {
                b.kind=func_ov002_022a6fec((int)board,b.side,CursorPos(board).x);
            }
            break;
        }
        if (b.kind==11) {
            int index;
            int side=b.side;
            int count=board->players[side].count;
            if (count!=0) {
                index=b.idx;
                if (data_02104bac.repeat&0x20) {
                    if (side==(data_ov002_022cd73c.player^1)) index++;
                    else index--;
                }
                if (data_02104bac.repeat&0x10) {
                    if (side==(data_ov002_022cd73c.player^1)) index--;
                    else index++;
                }
                if (index<0) index=count-1;
                if (index>=count) index=0;
                if (func_ov002_0229da1c(&board->players[side],index)) func_ov002_022a82d4((char *)board,0);
                b.idx=index;
                b.flag=1;
            } else { b.idx=0; b.flag=0; }
        } else {
            if (data_02104bac.repeat&0x20) Move(&b,data_ov002_022ca490,data_ov002_022ca480);
            if (data_02104bac.repeat&0x10) Move(&b,data_ov002_022ca480,data_ov002_022ca490);
            b.flag=1;
        }
        if (b.side!=board->current.side || b.kind!=board->current.kind || b.idx!=board->current.idx) {
            Notify();
            func_02037208(0x38,-1,0,3);
            changed=1;
        }
    }
    if (b.kind==11 && board->players[b.side].count==0) { b.kind=7; b.idx=0; }
    RAW(board->current)=RAW(board->saved)=RAW(b);
    if (changed) return;
    if (data_ov002_022d1a9c.f0==0) return;
    if (Released()&1) {
        if (func_ov002_022a8454((char *)board)) func_ov002_022aead0(&data_ov002_022d1a9c);
        else func_ov002_022aea30(&data_ov002_022d1a9c,1);
    } else if (data_02104bac.pressed&0x400) func_ov002_022aeb60(&data_ov002_022d1a9c);
    else if (data_02104bac.pressed&2) {
        if (data_ov002_022d0f2c.fc8) func_ov002_022aeb60(&data_ov002_022d1a9c);
        else func_ov002_022aebec(&data_ov002_022d1a9c);
    } else if (data_02104bac.pressed&0x300) {
        if (func_ov002_022ae718(&data_ov002_022d1a9c.f0)) {
            b.side=data_ov002_022cd73c.player; b.kind=13; b.idx=0;
            RAW(board->current)=RAW(board->saved)=RAW(b);
            Notify();
            func_ov002_022aead0(&data_ov002_022d1a9c);
        } else if (!func_ov002_022a1870(data_ov002_022d11bc)) func_ov002_022aeb60(&data_ov002_022d1a9c);
    }
    if (!(data_02104bac.prev&4)) return;
    if (!(data_02104bac.pressed&0xf0)) return;
    if (data_02104bac.pressed&0x30) data_02104f50.page ^=1;
    if (data_02104bac.pressed&0xc0) data_02104f50.page ^=2;
    func_ov002_022aa7b8(board);
    data_ov002_022d1a48.f0=0;
}
