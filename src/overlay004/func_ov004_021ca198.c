/* The deck-choice overlay's main scene: tile animation, set-up, the per-frame
 * step and the exit. The overlay's state is defined here. It is one object:
 * func_ov004_021cab44 clears all 0x609c bytes of it with one call. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    char pad0[12];
    u32 value;
    char pad10[0x38];
    int active;
    char pad4c[4];
    u8 wins, losses, draws, unused;
} Entry;
typedef struct {
    int frame;
    int text[15];
    int unk40, unk44;
    int nextScreen, screen;
    int unk50, step, unk58, fade, reset;
    char pad64[0x3ba8];
    u32 count[2];
    u32 cards[2][10];
    char pad3c64[0xc4];
    Entry records[60];
    char pad50d8[0x400];
    u16 tiles[0x500];               /* tile maps; unk40 picks the layout */
    int palette[8];
    char background[0x98];
    char cursor[0x10c];
} State;
State data_ov004_0220b500 = {0};

typedef struct { int f0, f4; short next, f0a; } Node;
typedef struct { int header; short value; } Packet;
typedef struct {
    void *resource;
    int unused;
    void *dest;
    int offset;
    u16 size, pad;
    u16 kind:4, enabled:1, rest:11;
    u16 pad16;
    u32 x:7, y:7, bank:3, other:15;
    u32 a:8, b:8, reserved:16;
    u32 pad20, pad24;
} Image;
typedef struct { unsigned int a,b; char pad[0x14]; unsigned int low8:8; unsigned int :24; unsigned int pad20; unsigned int :17; unsigned int mid4:4; unsigned int :11; } state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct { u32 count; char pad[8]; u16 cards[126]; } Deck;
typedef struct {
    char pad0[0x3c];
    int unk3c;
    char pad40[0xb3c];
    int music, lastMusic;
    u32 opponent;
    int unkb88;
    char padb8c[0x10];
    int result;
    int unkba0;
    char padba4[8];
    int recordIndex;
    int unkbb0, unkbb4;
    char padbb8[4];
    int unkbbc, unkbc0;
    char padbc4[0x74];
    u32 random;
    int unkc3c, unkc40, unkc44, unkc48;
} Global;
extern Global data_021040ac;
extern struct { u32 first; unsigned int mode:3; unsigned int rest:29; } data_02104f4c;
extern state_t data_02102c90;
extern Deck data_02104cf8[2];
extern int data_020b4728[];
extern int func_ov006_021b3fd8(void),func_ov006_021b4048(void),func_ov006_021b343c(void);
extern char data_ov004_02209adc[],data_ov004_02209aec[],data_ov004_02209b08[],data_ov004_02209b24[],data_ov004_02209b3c[],data_ov004_02209b54[],data_ov004_02209b6c[],data_ov004_02209b84[],data_ov004_02209b9c[],data_ov004_02209bb8[];
extern char data_ov004_0221159c[], data_ov004_022915e8[];
extern int func_02000ef8(void);
extern void func_020018d4(int);
extern void func_0200197c(int,int,int);
extern void func_02001ba4(void);
extern void func_02001bc8(u16 *,u16,u16);
extern void func_02001d0c(state_t *,int,int);
extern void func_02001d68(int);
extern void Task_Invoke(void *);
extern void func_02001e94(Dims02001e94 *,u16 *,int,int);
extern void func_02004f58(int,int,int,int,int,int);
extern int func_020054a4(int,int);
extern void func_020057dc(void *);
extern void func_0200592c(void);
extern void func_02005bfc(int);
extern int func_02005c60(int);
extern void func_02005ca0(int which);
extern Node *func_02005dac(int which, int slot_i);
extern void func_02005e20(int which);
extern void func_02006918(void);
extern void *func_02006c0c(void *,int,int);
extern void func_020071a4(int,int,int);
extern int func_02008888(void);
extern int func_020092e0(Entry *);
extern int func_02009494(void *);
extern int func_0201261c(void);
extern int func_0201cfa0(void);
extern int func_0201cfe0(void);
extern void *func_0201d040(void);
extern void func_0201d050(void *p);
extern int func_0201d060(void);
extern void func_0201d400(void);
extern int func_0201d47c(Image *);
extern void func_0201d5c0(int,int);
extern int func_0201e5b8(Image *);
extern void func_0201e7e0(void);
extern int func_0202adf8(int);
extern void func_0202ae1c(int);
extern void func_0202af40(void);
extern void func_0202c070(int);
extern int func_0202c0c0(int);
extern void func_0202c1ac(void);
extern void func_02032624(void *);
extern int func_02034810(void);
extern int func_020373cc(int,int,int,int);
extern void func_0208c884(u16 *,int);
extern void func_0208c8b0(u32);
extern void func_0208c8cc(u32,u32,u32);
extern void func_0208c940(void);
extern int func_0208cc90(void);
extern int func_0208ced4(void);
extern int func_0208cee8(void);
extern int func_0208cefc(void);
extern int func_0208cf20(void);
extern int func_0208cf44(void);
extern int func_0208cf58(void);
extern void func_0208cfa4(u16);
extern void func_0208d030(u16);
extern void func_0208d0bc(u16);
extern void func_0208d138(u16);
extern void func_0208d1e4(int);
extern void func_0208d6f4(u16);
extern void func_0208d7ac(u16);
extern void func_0208d8c0(u16);
extern void func_0208da2c(int);
extern int func_0208ddec(void);
extern int func_0208de94(void);
extern int func_0208df0c(void);
extern int func_0208e120(void);
extern u16 *func_0208e1cc(void);
extern void func_0208e2f4(u16 *,int,int);
extern void func_0208e318(int *,int,int,int,int);
extern void func_02094504(int,void *,int);
extern void func_02094550(int *,int *,unsigned int);
extern void func_020945f4(void *,int,unsigned int);
extern void func_ov004_021c9eec(void);
extern void func_ov004_021c9f94(void *);
extern void func_ov004_021c9fcc(void *,int,int,int,int);
extern void func_ov004_021cb9e4(void);
extern int func_ov004_021cda8c(void);
extern int func_ov004_021cdd1c(void);
extern void func_ov004_021ce4a8(void);
extern int func_ov004_021cf638(void);
extern int func_ov004_021cfb84(void);
extern void func_ov004_021d06ac(void);
extern int func_ov004_021d2520(void);
extern int func_ov004_021d2ec4(void);
extern void func_ov004_021d3390(void);
extern int func_ov004_021d3578(void);
extern int func_ov004_021d3818(void);
extern int func_ov004_021d8648(char *);
extern void func_ov004_021d8798(void *,void *,int);
extern void func_ov004_021d8cd0(void *);
#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))

void func_ov004_021ca198(void)
{
    Packet p;
    State *state = &data_ov004_0220b500;
    int random = func_02034810();
    p.value = (random << 8) / 128;
    p.header = 0x40f02000;
    *(Packet *)func_02005dac(1, 0) = p;
    if (data_ov004_0220b500.unk40 != 0) {
        int t = state->frame;
        int phase = (t / 20) % 12;
        int digit = (t / 6) % 40;
        int a = 0;
        int b = 0;
        int row, y, x;
        if (phase >= 3 && phase < 6) a = phase - 2;
        if (phase >= 9 && phase < 12) b = phase - 8;
        for (row = 0, y = 0; row < 4; row++, y += 32) {
            for (x = 0; x < 4; x++) {
                u16 v;
                if (a != 0) v = state->tiles[(a-1)*4 + y + x + 0x400]; else v = 0;
                ((u16 *)func_0208e120() + y + x)[0x106] = v;
                if (b != 0) v = state->tiles[(b-1)*4 + y + x + 0x480]; else v = 0;
                ((u16 *)func_0208e120() + y + x)[0x116] = v;
            }
        }
        for (row = 0; row < 10; row++) {
            y = row * 32;
            for (x = 0; x < 10; x++) {
                u16 v;
                if (digit < 9) v = state->tiles[(digit / 3)*320 + (digit % 3)*10 + y + x]; else v = 0;
                ((u16 *)func_0208e120() + y + x)[0x8b] = v;
            }
        }
    } else {
        int phase = (state->frame / 20) % 12;
        int a = 0;
        int b = 0;
        int row, y, x;
        if (phase >= 3 && phase < 6) a = phase - 2;
        if (phase >= 9 && phase < 12) b = phase - 8;
        for (row = 0, y = 0; row < 4; row++, y += 32) {
            for (x = 0; x < 4; x++) {
                u16 v;
                if (a != 0) v = state->tiles[(a-1)*4 + y + x]; else v = 0;
                ((u16 *)func_0208e120() + y + x)[0x6b] = v;
                if (b != 0) v = state->tiles[(b-1)*4 + y + x + 0x200]; else v = 0;
                ((u16 *)func_0208e120() + y + x)[0x71] = v;
            }
        }
    }
}

void func_ov004_021ca4f8(void) {
    State *self = &data_ov004_0220b500;
    char *name;
    Image a;
    Image b;
    u16 colors[16];
    int text;
    char *dest;
    func_0208cf58(); func_0208cf44(); func_0208cf20(); func_0208cefc(); func_0208cee8(); func_0208ced4();
    func_0208da2c(2); func_0208d8c0(1); func_0208d7ac(0x40); func_0208d6f4(0x20);
    REG32(0x04000000) = (REG32(0x04000000) & 0xffcfffef) | 0x200010;
    func_0201d5c0(4,2);
    func_ov004_021c9fcc(data_ov004_0220b500.background,(int)data_ov004_02209adc,1,0x3400,0);
    func_0201d47c(&a);
    if (data_ov004_0220b500.unk40 != 0)
        name = data_ov004_02209aec;
    else
        name = data_ov004_02209b08;
    a.resource = func_02006c0c(name,4,0);
    a.offset=0;
    a.kind=4;
    a.enabled=1;
    a.size=0;
    func_0201e5b8(&a); Task_Invoke(a.resource);
    REG16(0x0400000e)=(REG16(0x0400000e)&~3)|3;
    REG32(0x0400001c)=0;
    REG16(0x0400000e)=(REG16(0x0400000e)&0x43)|0x684;
    func_02094504(0,(void *)func_0208ddec(),0x40);
    REG16(0x0400000c)=(REG16(0x0400000c)&~3)|3;
    REG32(0x04000018)=0;
    REG16(0x0400000c)=(REG16(0x0400000c)&0x43)|0x490;
    func_02094504(0,(void *)func_0208de94(),0x40);
    if (self->unk40) {
        func_0201d47c(&b);
        b.resource=func_02006c0c(data_ov004_02209b24,4,0);
        b.kind=3;
        b.offset=0x40; b.dest=0; b.bank=3; b.enabled=1; b.size=0;
        func_0201e5b8(&b); Task_Invoke(b.resource);
        func_0201d47c(&b);
        b.resource=func_02006c0c(data_ov004_02209b3c,4,0);
        b.kind=2; b.offset=0x1840; b.dest=self->tiles; b.bank=2; b.enabled=1; b.size=0;
        func_0201e5b8(&b); Task_Invoke(b.resource);
        func_0201d47c(&b);
        b.resource=func_02006c0c(data_ov004_02209b54,4,0);
        b.kind=2; b.offset=0x40; b.dest=&self->tiles[0x400]; b.bank=2; b.enabled=1; b.size=0x200;
        func_0201e5b8(&b); Task_Invoke(b.resource);
        func_0201d47c(&b);
        b.resource=func_02006c0c(data_ov004_02209b6c,4,0);
        b.kind=2; b.offset=0xc40; b.dest=&self->tiles[0x480]; b.bank=2; b.enabled=1; b.size=0x400;
        func_0201e5b8(&b); Task_Invoke(b.resource);
    } else {
        func_0201d47c(&b);
        b.resource=func_02006c0c(data_ov004_02209b84,4,0);
        b.kind=3; b.offset=0x40; b.dest=0; b.bank=3; b.enabled=1; b.size=0;
        func_0201e5b8(&b); Task_Invoke(b.resource);
        func_0201d47c(&b);
        b.resource=func_02006c0c(data_ov004_02209b9c,4,0);
        b.kind=2; b.offset=0x40; b.dest=self->tiles; b.bank=2; b.enabled=1; b.size=0;
        func_0201e5b8(&b); Task_Invoke(b.resource);
        func_0201d47c(&b);
        b.resource=func_02006c0c(data_ov004_02209bb8,4,0);
        b.kind=2; b.offset=0x4040; b.dest=&self->tiles[0x200]; b.bank=2; b.enabled=1; b.size=0x200;
        func_0201e5b8(&b); Task_Invoke(b.resource);
    }
    REG16(0x0400000a)=(REG16(0x0400000a)&~3)|3;
    REG32(0x04000014)=0;
    REG16(0x0400000a)=(REG16(0x0400000a)&0x43)|0x21c;
    func_02094504(0,(void *)func_0208df0c(),0x20);
    func_02001bc8(colors,0x3860,0x779b);
    func_02094550((int *)colors,(int *)0x05000040,0x20);
    func_02094550(data_020b4728,(int *)0x05000000,0x20);
    func_02001d68(data_02104f4c.mode);
    func_02001d0c(&data_02102c90,0x20,2);
    text=func_0202c0c0(self->unk40+0x3ca);
    dest=(char *)func_0208df0c();
    func_02094504(0,dest+0x20,0x800);
    func_02004f58((int)&data_02102c90,text,(int)dest+0x20,0x80-func_020054a4(text,0xc)/2,4,0xc);
    func_02001e94((Dims02001e94 *)&data_02102c90,func_0208e1cc()+0x260,1,2);
    REG32(0x04000000)=(REG32(0x04000000)&~0x1f00)|0x1e00;
    func_0208c940();
    data_021040ac.lastMusic=data_021040ac.music;
    data_021040ac.music=0x27;
    func_020373cc(0x27,1,0,-1);
}

int func_ov004_021cab44(void) {
    State *p=&data_ov004_0220b500;
    func_020945f4(p,0,sizeof(State));
    func_02032624((void *)1);
    data_ov004_0220b500.fade = 16;
    func_0208c884((u16 *)0x0400006c,-data_ov004_0220b500.fade);
    func_0208c884((u16 *)0x0400106c,-data_ov004_0220b500.fade);
    func_0208e318((int *)0x04000050,1,63,16,0);
    REG16(0x04001050)=0;
    REG16(0x04000304)|=0x8000;
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0,(void *)0x06800000,0xa4000);
    func_0208cc90();
    func_02094504(0xc0,(void *)0x07000000,0x400);
    func_02094504(0xc0,(void *)0x07000400,0x400);
    func_02094504(0,(void *)0x05000000,0x400);
    func_02094504(0,(void *)0x05000400,0x400);
    REG32(0x04000000)&=~0x1f00;
    REG32(0x04001000)&=~0x1f00;
    REG32(0x04000000)&=~0xe000;
    REG32(0x04001000)&=~0xe000;
    func_020018d4(0x20);
    func_0200197c(4,(int)data_ov004_0221159c,0x80000);
    func_02001d68(data_02104f4c.mode);
    func_0202adf8((int)data_ov004_0220b500.text);
    func_0202ae1c(data_02104f4c.mode);
    func_0202c070(data_02104f4c.mode);
    func_0208c8cc(1,0,0);
    func_0208d138(4);func_0208d0bc(8);func_0208d030(0x80);func_0208cfa4(0x100);func_0208c8b0(0);
    REG32(0x04001000)=(REG32(0x04001000)&0xffcfffef)|0x200010;
    func_0201d5c0(9,2);
    { u32 bits=(REG32(0x04001000)&0x1f00)>>8; REG32(0x04001000)=(REG32(0x04001000)&~0x1f00)|((bits|16)<<8); }
    func_ov004_021d8648(data_ov004_022915e8);
    func_0208c940();
    REG32(0x04001000)|=0x10000;
    func_ov004_021c9eec();
    func_0201e7e0();func_02005bfc(1);func_02005bfc(2);
    func_020092e0(data_ov004_0220b500.records);
    func_0208e2f4((u16 *)0x04001050,28,-16);
    func_0208c884((u16 *)0x0400106c,0);
    switch((int)func_0201d040()) { case 1: case 2:
        func_ov004_021d8798(data_ov004_022915e8,(void *)func_0202c0c0(0xe8),1);
        { int n=data_021040ac.recordIndex;
          if(n>=0) {
            switch(data_021040ac.result) {
            case 1: p->records[n].wins++; break;
            case 2: p->records[n].losses++; break;
            case 3: p->records[n].draws++; break;
            }
            func_02009494(p->records);
          }
        }
        func_02008888();func_ov004_021d8cd0(data_ov004_022915e8); break;
    }
    func_0208c884((u16 *)0x0400106c,-p->fade);
    REG16(0x04001050)=0;
    return 1;
}

int func_ov004_021caedc(void) {
    State *s = &data_ov004_0220b500;
    if (func_0201cfa0() != 0) {
        switch ((unsigned)func_0201d040()) {
        case 4: s->nextScreen = 1; s->step = 0x13; break;
        case 5: s->nextScreen = 1; s->step = 0x16; break;
        case 3: {
            unsigned count;
            int i;
            unsigned j;
            Deck *src = data_02104cf8;
            State *dst = s;
            for (i = 0; i < 2; i++) {

                count = src->count;
                s->count[i] = count;
                for (j = 0; j < count; j++)
                    dst->cards[0][j] = src->cards[j];
                src++;
                dst = (State *)((char *)dst + 0x28);
            }
            s->nextScreen = 3; s->step = 0x11;
            break;
        }
        case 1: s->nextScreen = 1; s->step = 4; break;
        case 2:
            s->nextScreen = 1;
            if (data_021040ac.result == 0) s->step = 9;
            else s->step = 4;
            break;
        default: s->nextScreen = 1; s->step = 4; break;
        }
    } else {
        if (func_0201d060() != 0) {
            s->nextScreen = 0; s->step = 0; s->unk58 = 0;
            func_0201d050(0);
        } else { s->nextScreen = 0; s->step = 1; }
    }
    s->screen = s->nextScreen == 0;
    return 1;
}

int func_ov004_021cb060(void) {
    State *s = &data_ov004_0220b500;
    s->reset = 0;
    if (s->nextScreen != s->screen) {
        if (++s->fade > 16) {
            s->fade = 16;
            switch (s->screen) {
            case 0: func_ov004_021cdd1c(); break;
            case 1: func_ov004_021cfb84(); break;
            case 3: func_ov004_021d2520(); break;
            case 4: func_ov004_021d3818(); break;
            }
            s->screen = s->nextScreen;
            switch (s->screen) {
            case 0: func_ov004_021cb9e4(); break;
            case 1: func_ov004_021ce4a8(); break;
            case 3: func_ov004_021d06ac(); break;
            case 4: func_ov004_021d3390(); break;
            case 5:
            case 6:
            case 7:
            case 8: return 1;
            case 11: func_0201d400(); return 1;
            }
        }
    } else if (s->fade > 0) {
        --s->fade;
    }
    switch (s->screen) {
    case 0: if (func_ov004_021cda8c() != 0) return 1; break;
    case 1: if (func_ov004_021cf638() != 0) return 1; break;
    case 3: if (func_ov004_021d2ec4() != 0) return 1; break;
    case 4: if (func_ov004_021d3578() != 0) return 1; break;
    }
    s->frame++;
    func_02005e20(1);
    func_02005e20(2);
    func_02005ca0(1);
    func_02005ca0(2);
    func_0208e318((int *)0x04000050, 1, 0x3f, 16, 0);
    func_0208c884((unsigned short *)0x0400006c, -s->fade);
    func_0208c884((unsigned short *)0x0400106c, -s->fade);
    return 0;
}

int func_ov004_021cb278(void) {
    func_ov004_021c9f94(data_ov004_0220b500.background);
    return 1;
}

int func_ov004_021cb290(void) {
    State *src = &data_ov004_0220b500;
    int i;
    u32 j;
    Deck *dst;
    State *row;
    func_0208e2f4((volatile u16 *)0x04000050,63,-16);
    func_0208e2f4((volatile u16 *)0x04001050,63,-16);
    func_0208c884((u16 *)0x0400006c,0);
    func_0208c884((u16 *)0x0400106c,0);
    func_ov004_021c9f94(data_ov004_0220b500.cursor);
    func_02005c60(1);
    func_02005c60(2);
    func_02001ba4();
    func_0202c1ac();
    func_0202af40();
    func_02006918();
    switch (data_ov004_0220b500.screen) {
    case 5:
        if (func_0201d060()) {
            data_021040ac.opponent = data_021040ac.random % 18;
            if (func_0201cfe0()) {
                data_021040ac.unkc3c=0;
                data_021040ac.unkc40=0;
                data_021040ac.unkc44=2;
            } else {
                data_021040ac.unkc3c=1;
                data_021040ac.unkc40=2;
                data_021040ac.unkc44=0;
            }
            data_021040ac.unkbbc=0;
            data_021040ac.unkbc0=0;
            data_021040ac.unkbb0=0;
            data_021040ac.unkbb4=-1;
            data_021040ac.unkc48=2;
            if (func_0201d040()==(void *)2) data_021040ac.unkb88=1;
            else data_021040ac.unkb88=0;
            data_021040ac.unkba0=0;
            func_020057dc(func_0201261c);
            return 0;
        }
        break;
    case 6:
        func_020057dc(func_0201261c);
        return 0;
    case 8:
        if (func_0201d040()==(void *)4)
            func_020071a4(5,6,(int)func_ov006_021b3fd8);
        else
            func_020071a4(5,6,(int)func_ov006_021b4048);
        return 0;
    case 7:
        dst=data_02104cf8;
        row=src;
        for(i=0;i<2;i++) {
            dst->count=src->count[i];
            for(j=0;j<dst->count;j++) {
                dst->cards[j]=row->cards[0][j];
            }
            dst++;
            row=(State *)((char *)row+sizeof(src->cards[0]));
        }
        func_020071a4(5,6,(int)func_ov006_021b343c);
        return 0;
    }
    data_021040ac.recordIndex=-1;
    func_02032624(0);
    if (func_02000ef8()) return 0;
    else return 1;
}
