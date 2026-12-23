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
extern Ctl data_ov002_022d0e4c;
extern Info data_ov002_022d1830;
extern Cursor data_ov002_022d1968;
extern Pad data_02104acc;
extern Duel data_ov002_022cd65c;
extern const signed char data_ov002_022ca390[],data_ov002_022ca3a0[],data_ov002_022ca380[],data_ov002_022ca370[];
extern Obj data_ov002_022d19bc;
extern int data_ov002_022d10dc[];
typedef struct { u32 pad:3; u32 page:2; u32 rest:27; } Page;
extern Page data_02104e70;
extern void func_ov002_022a6cc8(Point *out, char *tbl, int side, int kind, int extra);
extern int func_ov002_022a6eb0(int,int,int);
extern int func_ov002_0229df00(struct State *,int);
extern int func_ov002_0229d90c(void *,int);
extern void func_ov002_022a8198(char *,int);
extern int func_ov002_022a8318(char *);
extern int func_020371b8(int,int,int,int);
extern int func_ov002_022ae8f4(void *,int);
extern void func_ov002_022ae994(Obj *);
extern void func_ov002_022aea24(void *);
extern void func_ov002_022aeab0(Obj *);
extern int func_ov002_022ae5dc(unsigned short *);
extern int func_ov002_022a1760(int *);
extern void func_ov002_022aa67c(void *);
static inline void CopyBits(Bits *dst, const Bits *src) { dst->raw=src->raw; }
static inline int GetKind(const Bits *b) { return b->kind; }
static inline _Bool IsBusy(void) { return data_ov002_022d0e4c.busy>0; }
static inline u16 Released(void) { return ~data_02104acc.prev & (data_02104acc.prev^data_02104acc.held); }
static inline void Move(Bits *p, const signed char *theirs, const signed char *ours) {
    int n=p->side==(data_ov002_022cd65c.player^1) ? theirs[p->kind] : ours[p->kind];
    _Bool flip=n<0;
    p->side ^= flip;
    p->kind=n<0 ? -1-n : n;
    p->idx=0;
}
static inline Point CursorPos(Board *board) {
    Point p;
    func_ov002_022a6cc8(&p,(char *)board,board->current.side,board->current.kind,board->current.idx);
    return p;
}
static inline void Notify(void) {
    data_ov002_022d1968.flag=1;
    data_ov002_022d1830.value=0xffff;
}
void func_ov002_022a73a4(Board *board) {
    Bits b;
    int changed=0;
    if (IsBusy() != 0) return;
    CopyBits(&b,&board->current);
    if (!(data_02104acc.prev&4)) {
        for (;;) {
            if (!(data_02104acc.repeat&0x40)) break;
            Move(&b,data_ov002_022ca3a0,data_ov002_022ca390);
            if (b.kind==11) {
                int side=b.side;
                if (board->players[side].count==0) { CopyBits(&board->current,&b); continue; }
                b.idx=func_ov002_0229df00(&board->players[side],CursorPos(board).x);
            } else if (GetKind(&board->current)==11) {
                b.kind=func_ov002_022a6eb0((int)board,b.side,CursorPos(board).x);
            }
            break;
        }
        for (;;) {
            if (!(data_02104acc.repeat&0x80)) break;
            Move(&b,data_ov002_022ca390,data_ov002_022ca3a0);
            if (b.kind==11) {
                int side=b.side;
                if (board->players[side].count==0) { CopyBits(&board->current,&b); continue; }
                b.idx=func_ov002_0229df00(&board->players[side],CursorPos(board).x);
            } else if (GetKind(&board->current)==11) {
                b.kind=func_ov002_022a6eb0((int)board,b.side,CursorPos(board).x);
            }
            break;
        }
        if (b.kind==11) {
            int index;
            int side=b.side;
            int count=board->players[side].count;
            if (count!=0) {
                index=b.idx;
                if (data_02104acc.repeat&0x20) {
                    if (side==(data_ov002_022cd65c.player^1)) index++;
                    else index--;
                }
                if (data_02104acc.repeat&0x10) {
                    if (side==(data_ov002_022cd65c.player^1)) index--;
                    else index++;
                }
                if (index<0) index=count-1;
                if (index>=count) index=0;
                if (func_ov002_0229d90c(&board->players[side],index)) func_ov002_022a8198((char *)board,0);
                b.idx=index;
                b.flag=1;
            } else { b.idx=0; b.flag=0; }
        } else {
            if (data_02104acc.repeat&0x20) Move(&b,data_ov002_022ca380,data_ov002_022ca370);
            if (data_02104acc.repeat&0x10) Move(&b,data_ov002_022ca370,data_ov002_022ca380);
            b.flag=1;
        }
        if (b.side!=board->current.side || b.kind!=board->current.kind || b.idx!=board->current.idx) {
            Notify();
            func_020371b8(0x38,-1,0,3);
            changed=1;
        }
    }
    if (b.kind==11 && board->players[b.side].count==0) { b.kind=7; b.idx=0; }
    board->current.raw=board->saved.raw=b.raw;
    if (changed) return;
    if (data_ov002_022d19bc.f0==0) return;
    if (Released()&1) {
        if (func_ov002_022a8318((char *)board)) func_ov002_022ae994(&data_ov002_022d19bc);
        else func_ov002_022ae8f4(&data_ov002_022d19bc,1);
    } else if (data_02104acc.pressed&0x400) func_ov002_022aea24(&data_ov002_022d19bc);
    else if (data_02104acc.pressed&2) {
        if (data_ov002_022d0e4c.fc8) func_ov002_022aea24(&data_ov002_022d19bc);
        else func_ov002_022aeab0(&data_ov002_022d19bc);
    } else if (data_02104acc.pressed&0x300) {
        if (func_ov002_022ae5dc(&data_ov002_022d19bc.f0)) {
            b.side=data_ov002_022cd65c.player; b.kind=13; b.idx=0;
            board->current.raw=board->saved.raw=b.raw;
            Notify();
            func_ov002_022ae994(&data_ov002_022d19bc);
        } else if (!func_ov002_022a1760(data_ov002_022d10dc)) func_ov002_022aea24(&data_ov002_022d19bc);
    }
    if (!(data_02104acc.prev&4)) return;
    if (!(data_02104acc.pressed&0xf0)) return;
    if (data_02104acc.pressed&0x30) data_02104e70.page ^=1;
    if (data_02104acc.pressed&0xc0) data_02104e70.page ^=2;
    func_ov002_022aa67c(board);
    data_ov002_022d1968.f0=0;
}
