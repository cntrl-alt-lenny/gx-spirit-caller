/* The deck-choice overlay's main scene: tile animation, set-up, the per-frame
 * step and the exit. The overlay's state is defined here. It is one object:
 * func_ov004_021caa64 clears all 0x609c bytes of it with one call. */
#include "../game/ov004_core.h"
#include <nitro/g2.h>
#include <nitro/gx.h>
#include <nitro/mi.h>

Ov004Scene data_ov004_0220b2a0 = {0};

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
extern Global data_02103fcc;
extern struct { u32 first; unsigned int mode:3; unsigned int rest:29; } data_02104e6c;
extern state_t data_02102bb0;
extern Deck data_02104c18[2];
extern int data_020b4634[];
extern int func_ov006_021b3ed8(void),func_ov006_021b3f48(void),func_ov006_021b333c(void);
extern char data_ov004_0220987c[],data_ov004_0220988c[],data_ov004_022098a8[],data_ov004_022098c4[],data_ov004_022098dc[],data_ov004_022098f4[],data_ov004_0220990c[],data_ov004_02209924[],data_ov004_0220993c[],data_ov004_02209958[];
extern char data_ov004_0221133c[], data_ov004_02291388[];
extern int func_02000ef8(void);
extern void func_020018b4(int);
extern void func_0200195c(int,int,int);
extern void func_02001b84(void);
extern void func_02001ba8(u16 *,u16,u16);
extern void func_02001cec(state_t *,int,int);
extern void func_02001d48(int);
extern void Task_Invoke(void *);
extern void func_02001e74(Dims02001e94 *,u16 *,int,int);
extern void func_02004f3c(void *text, char *string, char *dest, int x, int y, int size);
extern int func_02005488(char *string, int size);
extern void func_020057c0(void *);
extern void func_02005910(void);
extern void func_02005be0(int);
extern void func_02005c44(int);
extern void func_02005c84(int which);
extern Node *func_02005d90(int which, int slot_i);
extern void func_02005e04(int which);
extern void func_020068fc(void);
extern void *func_02006bf0(void *,int,int);
extern void func_02007188(int,int,int);
extern int func_0200886c(void);
extern int func_020092c4(Ov004Record *);
extern int func_02009478(void *);
extern int func_020125e8(void);
extern int func_0201cf4c(void);
extern int func_0201cf8c(void);
extern void *func_0201cfec(void);
extern void func_0201cffc(void *p);
extern int func_0201d00c(void);
extern void func_0201d3ac(void);
extern int func_0201d428(Image *);
extern void func_0201d56c(int,int);
extern int func_0201e564(Image *);
extern void func_0201e78c(void);
extern int func_0202ada4(int);
extern void func_0202adc8(int);
extern void func_0202aeec(void);
extern void func_0202c01c(int);
extern char *func_0202c06c(int);
extern void func_0202c158(void);
extern void func_020325d0(void *);
extern int func_020347c0(void);
extern int func_0203737c(int,int,int,int);
extern int func_0208cba8(void);
extern int func_0208cdec(void);
extern int func_0208ce00(void);
extern int func_0208ce14(void);
extern int func_0208ce38(void);
extern int func_0208ce5c(void);
extern int func_0208ce70(void);
extern void func_0208e2f4(u16 *,int,int);
extern void func_ov004_021c9e0c(void);
extern void func_ov004_021c9eb4(void *);
extern void func_ov004_021c9eec(void *,int,int,int,int);
extern void func_ov004_021cb904(void);
extern int func_ov004_021cd9ac(void);
extern int func_ov004_021cdc3c(void);
extern void func_ov004_021ce3c8(void);
extern int func_ov004_021cf558(void);
extern int func_ov004_021cfaa4(void);
extern void func_ov004_021d05cc(void);
extern int func_ov004_021d2440(void);
extern int func_ov004_021d2de4(void);
extern void func_ov004_021d32b0(void);
extern int func_ov004_021d3498(void);
extern int func_ov004_021d3738(void);
extern int func_ov004_021d855c(char *);
extern void func_ov004_021d86ac(void *,void *,int);
extern void func_ov004_021d8be4(void *);
#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))

void func_ov004_021ca0b8(void)
{
    Packet p;
    Ov004Scene *state = &data_ov004_0220b2a0;
    int random = func_020347c0();
    p.value = (random << 8) / 128;
    p.header = 0x40f02000;
    *(Packet *)func_02005d90(1, 0) = p;
    if (data_ov004_0220b2a0.unk40 != 0) {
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
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[0x106] = v;
                if (b != 0) v = state->tiles[(b-1)*4 + y + x + 0x480]; else v = 0;
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[0x116] = v;
            }
        }
        for (row = 0; row < 10; row++) {
            y = row * 32;
            for (x = 0; x < 10; x++) {
                u16 v;
                if (digit < 9) v = state->tiles[(digit / 3)*320 + (digit % 3)*10 + y + x]; else v = 0;
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[0x8b] = v;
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
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[0x6b] = v;
                if (b != 0) v = state->tiles[(b-1)*4 + y + x + 0x200]; else v = 0;
                ((u16 *)G2_GetBG2ScrPtr() + y + x)[0x71] = v;
            }
        }
    }
}

void func_ov004_021ca418(void) {
    Ov004Scene *self = &data_ov004_0220b2a0;
    char *name;
    Image a;
    Image b;
    u16 colors[16];
    char *text;
    char *dest;
    func_0208ce70(); func_0208ce5c(); func_0208ce38(); func_0208ce14(); func_0208ce00(); func_0208cdec();
    GX_SetBankForBG(2); GX_SetBankForOBJ(1); GX_SetBankForBGExtPltt(0x40); GX_SetBankForOBJExtPltt(0x20);
    REG32(0x04000000) = (REG32(0x04000000) & 0xffcfffef) | 0x200010;
    func_0201d56c(4,2);
    func_ov004_021c9eec(&data_ov004_0220b2a0.background,(int)data_ov004_0220987c,1,0x3400,0);
    func_0201d428(&a);
    if (data_ov004_0220b2a0.unk40 != 0)
        name = data_ov004_0220988c;
    else
        name = data_ov004_022098a8;
    a.resource = func_02006bf0(name,4,0);
    a.offset=0;
    a.kind=4;
    a.enabled=1;
    a.size=0;
    func_0201e564(&a); Task_Invoke(a.resource);
    REG16(0x0400000e)=(REG16(0x0400000e)&~3)|3;
    REG32(0x0400001c)=0;
    REG16(0x0400000e)=(REG16(0x0400000e)&0x43)|0x684;
    MIi_CpuClearFast(0,(void *)G2_GetBG3CharPtr(),0x40);
    REG16(0x0400000c)=(REG16(0x0400000c)&~3)|3;
    REG32(0x04000018)=0;
    REG16(0x0400000c)=(REG16(0x0400000c)&0x43)|0x490;
    MIi_CpuClearFast(0,(void *)G2_GetBG2CharPtr(),0x40);
    if (self->unk40) {
        func_0201d428(&b);
        b.resource=func_02006bf0(data_ov004_022098c4,4,0);
        b.kind=3;
        b.offset=0x40; b.dest=0; b.bank=3; b.enabled=1; b.size=0;
        func_0201e564(&b); Task_Invoke(b.resource);
        func_0201d428(&b);
        b.resource=func_02006bf0(data_ov004_022098dc,4,0);
        b.kind=2; b.offset=0x1840; b.dest=self->tiles; b.bank=2; b.enabled=1; b.size=0;
        func_0201e564(&b); Task_Invoke(b.resource);
        func_0201d428(&b);
        b.resource=func_02006bf0(data_ov004_022098f4,4,0);
        b.kind=2; b.offset=0x40; b.dest=&self->tiles[0x400]; b.bank=2; b.enabled=1; b.size=0x200;
        func_0201e564(&b); Task_Invoke(b.resource);
        func_0201d428(&b);
        b.resource=func_02006bf0(data_ov004_0220990c,4,0);
        b.kind=2; b.offset=0xc40; b.dest=&self->tiles[0x480]; b.bank=2; b.enabled=1; b.size=0x400;
        func_0201e564(&b); Task_Invoke(b.resource);
    } else {
        func_0201d428(&b);
        b.resource=func_02006bf0(data_ov004_02209924,4,0);
        b.kind=3; b.offset=0x40; b.dest=0; b.bank=3; b.enabled=1; b.size=0;
        func_0201e564(&b); Task_Invoke(b.resource);
        func_0201d428(&b);
        b.resource=func_02006bf0(data_ov004_0220993c,4,0);
        b.kind=2; b.offset=0x40; b.dest=self->tiles; b.bank=2; b.enabled=1; b.size=0;
        func_0201e564(&b); Task_Invoke(b.resource);
        func_0201d428(&b);
        b.resource=func_02006bf0(data_ov004_02209958,4,0);
        b.kind=2; b.offset=0x4040; b.dest=&self->tiles[0x200]; b.bank=2; b.enabled=1; b.size=0x200;
        func_0201e564(&b); Task_Invoke(b.resource);
    }
    REG16(0x0400000a)=(REG16(0x0400000a)&~3)|3;
    REG32(0x04000014)=0;
    REG16(0x0400000a)=(REG16(0x0400000a)&0x43)|0x21c;
    MIi_CpuClearFast(0,(void *)G2_GetBG1CharPtr(),0x20);
    func_02001ba8(colors,0x3860,0x779b);
    MIi_CpuCopyFast((int *)colors,(int *)0x05000040,0x20);
    MIi_CpuCopyFast(data_020b4634,(int *)0x05000000,0x20);
    func_02001d48(data_02104e6c.mode);
    func_02001cec(&data_02102bb0,0x20,2);
    text=func_0202c06c(self->unk40+0x3ca);
    dest=(char *)G2_GetBG1CharPtr();
    MIi_CpuClearFast(0,dest+0x20,0x800);
    func_02004f3c(&data_02102bb0,text,dest+0x20,0x80-func_02005488(text,0xc)/2,4,0xc);
    func_02001e74((Dims02001e94 *)&data_02102bb0,G2_GetBG1ScrPtr()+0x260,1,2);
    REG32(0x04000000)=(REG32(0x04000000)&~0x1f00)|0x1e00;
    GX_DispOn();
    data_02103fcc.lastMusic=data_02103fcc.music;
    data_02103fcc.music=0x27;
    func_0203737c(0x27,1,0,-1);
}

int func_ov004_021caa64(void) {
    Ov004Scene *p=&data_ov004_0220b2a0;
    MI_CpuFill8(p,0,sizeof(Ov004Scene));
    func_020325d0((void *)1);
    data_ov004_0220b2a0.fade = 16;
    GXx_SetMasterBrightness_((u16 *)0x0400006c,-data_ov004_0220b2a0.fade);
    GXx_SetMasterBrightness_((u16 *)0x0400106c,-data_ov004_0220b2a0.fade);
    G2x_SetBlendAlpha_((int *)0x04000050,1,63,16,0);
    REG16(0x04001050)=0;
    REG16(0x04000304)|=0x8000;
    func_02005910();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,(void *)0x06800000,0xa4000);
    func_0208cba8();
    MIi_CpuClearFast(0xc0,(void *)0x07000000,0x400);
    MIi_CpuClearFast(0xc0,(void *)0x07000400,0x400);
    MIi_CpuClearFast(0,(void *)0x05000000,0x400);
    MIi_CpuClearFast(0,(void *)0x05000400,0x400);
    REG32(0x04000000)&=~0x1f00;
    REG32(0x04001000)&=~0x1f00;
    REG32(0x04000000)&=~0xe000;
    REG32(0x04001000)&=~0xe000;
    func_020018b4(0x20);
    func_0200195c(4,(int)data_ov004_0221133c,0x80000);
    func_02001d48(data_02104e6c.mode);
    func_0202ada4((int)data_ov004_0220b2a0.text);
    func_0202adc8(data_02104e6c.mode);
    func_0202c01c(data_02104e6c.mode);
    GX_SetGraphicsMode(1,0,0);
    GX_SetBankForSubBG(4);GX_SetBankForSubOBJ(8);GX_SetBankForSubBGExtPltt(0x80);GX_SetBankForSubOBJExtPltt(0x100);GXS_SetGraphicsMode(0);
    REG32(0x04001000)=(REG32(0x04001000)&0xffcfffef)|0x200010;
    func_0201d56c(9,2);
    { u32 bits=(REG32(0x04001000)&0x1f00)>>8; REG32(0x04001000)=(REG32(0x04001000)&~0x1f00)|((bits|16)<<8); }
    func_ov004_021d855c(data_ov004_02291388);
    GX_DispOn();
    REG32(0x04001000)|=0x10000;
    func_ov004_021c9e0c();
    func_0201e78c();func_02005be0(1);func_02005be0(2);
    func_020092c4(data_ov004_0220b2a0.records);
    func_0208e2f4((u16 *)0x04001050,28,-16);
    GXx_SetMasterBrightness_((u16 *)0x0400106c,0);
    switch((int)func_0201cfec()) { case 1: case 2:
        func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(0xe8),1);
        { int n=data_02103fcc.recordIndex;
          if(n>=0) {
            switch(data_02103fcc.result) {
            case 1: p->records[n].wins++; break;
            case 2: p->records[n].losses++; break;
            case 3: p->records[n].draws++; break;
            }
            func_02009478(p->records);
          }
        }
        func_0200886c();func_ov004_021d8be4(data_ov004_02291388); break;
    }
    GXx_SetMasterBrightness_((u16 *)0x0400106c,-p->fade);
    REG16(0x04001050)=0;
    return 1;
}

int func_ov004_021cadfc(void) {
    Ov004Scene *s = &data_ov004_0220b2a0;
    if (func_0201cf4c() != 0) {
        switch ((unsigned)func_0201cfec()) {
        case 4: s->nextScreen = 1; s->step = 0x13; break;
        case 5: s->nextScreen = 1; s->step = 0x16; break;
        case 3: {
            unsigned count;
            int i;
            unsigned j;
            Deck *src = data_02104c18;
            for (i = 0; i < 2; i++) {
                count = src->count;
                s->cardCount[i] = count;
                for (j = 0; j < count; j++)
                    s->cards[i][j] = src->cards[j];
                src++;
            }
            s->nextScreen = 3; s->step = 0x11;
            break;
        }
        case 1: s->nextScreen = 1; s->step = 4; break;
        case 2:
            s->nextScreen = 1;
            if (data_02103fcc.result == 0) s->step = 9;
            else s->step = 4;
            break;
        default: s->nextScreen = 1; s->step = 4; break;
        }
    } else {
        if (func_0201d00c() != 0) {
            s->nextScreen = 0; s->step = 0; s->transition = 0;
            func_0201cffc(0);
        } else { s->nextScreen = 0; s->step = 1; }
    }
    s->screen = s->nextScreen == 0;
    return 1;
}

int func_ov004_021caf80(void) {
    Ov004Scene *s = &data_ov004_0220b2a0;
    s->busy = 0;
    if (s->nextScreen != s->screen) {
        if (++s->fade > 16) {
            s->fade = 16;
            switch (s->screen) {
            case 0: func_ov004_021cdc3c(); break;
            case 1: func_ov004_021cfaa4(); break;
            case 3: func_ov004_021d2440(); break;
            case 4: func_ov004_021d3738(); break;
            }
            s->screen = s->nextScreen;
            switch (s->screen) {
            case 0: func_ov004_021cb904(); break;
            case 1: func_ov004_021ce3c8(); break;
            case 3: func_ov004_021d05cc(); break;
            case 4: func_ov004_021d32b0(); break;
            case 5:
            case 6:
            case 7:
            case 8: return 1;
            case 11: func_0201d3ac(); return 1;
            }
        }
    } else if (s->fade > 0) {
        --s->fade;
    }
    switch (s->screen) {
    case 0: if (func_ov004_021cd9ac() != 0) return 1; break;
    case 1: if (func_ov004_021cf558() != 0) return 1; break;
    case 3: if (func_ov004_021d2de4() != 0) return 1; break;
    case 4: if (func_ov004_021d3498() != 0) return 1; break;
    }
    s->frame++;
    func_02005e04(1);
    func_02005e04(2);
    func_02005c84(1);
    func_02005c84(2);
    G2x_SetBlendAlpha_((int *)0x04000050, 1, 0x3f, 16, 0);
    GXx_SetMasterBrightness_((unsigned short *)0x0400006c, -s->fade);
    GXx_SetMasterBrightness_((unsigned short *)0x0400106c, -s->fade);
    return 0;
}

int func_ov004_021cb198(void) {
    func_ov004_021c9eb4(&data_ov004_0220b2a0.background);
    return 1;
}

int func_ov004_021cb1b0(void) {
    Ov004Scene *src = &data_ov004_0220b2a0;
    int i;
    u32 j;
    Deck *dst;
    func_0208e2f4((volatile u16 *)0x04000050,63,-16);
    func_0208e2f4((volatile u16 *)0x04001050,63,-16);
    GXx_SetMasterBrightness_((u16 *)0x0400006c,0);
    GXx_SetMasterBrightness_((u16 *)0x0400106c,0);
    func_ov004_021c9eb4(&data_ov004_0220b2a0.sprites);
    func_02005c44(1);
    func_02005c44(2);
    func_02001b84();
    func_0202c158();
    func_0202aeec();
    func_020068fc();
    switch (data_ov004_0220b2a0.screen) {
    case 5:
        if (func_0201d00c()) {
            data_02103fcc.opponent = data_02103fcc.random % 18;
            if (func_0201cf8c()) {
                data_02103fcc.unkc3c=0;
                data_02103fcc.unkc40=0;
                data_02103fcc.unkc44=2;
            } else {
                data_02103fcc.unkc3c=1;
                data_02103fcc.unkc40=2;
                data_02103fcc.unkc44=0;
            }
            data_02103fcc.unkbbc=0;
            data_02103fcc.unkbc0=0;
            data_02103fcc.unkbb0=0;
            data_02103fcc.unkbb4=-1;
            data_02103fcc.unkc48=2;
            if (func_0201cfec()==(void *)2) data_02103fcc.unkb88=1;
            else data_02103fcc.unkb88=0;
            data_02103fcc.unkba0=0;
            func_020057c0(func_020125e8);
            return 0;
        }
        break;
    case 6:
        func_020057c0(func_020125e8);
        return 0;
    case 8:
        if (func_0201cfec()==(void *)4)
            func_02007188(5,6,(int)func_ov006_021b3ed8);
        else
            func_02007188(5,6,(int)func_ov006_021b3f48);
        return 0;
    case 7:
        dst=data_02104c18;
        for(i=0;i<2;i++) {
            dst->count=src->cardCount[i];
            for(j=0;j<dst->count;j++) {
                dst->cards[j]=src->cards[i][j];
            }
            dst++;
        }
        func_02007188(5,6,(int)func_ov006_021b333c);
        return 0;
    }
    data_02103fcc.recordIndex=-1;
    func_020325d0(0);
    if (func_02000ef8()) return 0;
    else return 1;
}
